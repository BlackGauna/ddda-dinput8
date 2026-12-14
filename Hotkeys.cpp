#include "stdafx.h"
#include "Hotkeys.h"
#include "dinput8.h"
#include "InGameUI.h"

namespace
{

DWORD menuPause;
void(*keys[0x100])() = { nullptr };

// DirectInput reads scan codes (Wine/Proton ignores events without one), and polls once per
// frame, so send scan codes and hold each key long enough to be seen.
DWORD keyHoldTime;
void SendKey(DWORD vKey, bool up)
{
	INPUT input = { INPUT_KEYBOARD, {} };
	input.ki.wVk = (WORD)vKey;
	input.ki.wScan = (WORD)MapVirtualKey(vKey, MAPVK_VK_TO_VSC);
	input.ki.dwFlags = KEYEVENTF_SCANCODE | (up ? KEYEVENTF_KEYUP : 0);
	if (vKey == VK_LEFT || vKey == VK_RIGHT || vKey == VK_UP || vKey == VK_DOWN)
		input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
	SendInput(1, &input, sizeof(INPUT));
}

void SendKeyPress(DWORD vKey)
{
	SendKey(vKey, false);
	Sleep(keyHoldTime);
	SendKey(vKey, true);
	Sleep(keyHoldTime);
}

DWORD WINAPI hotkeyProc(LPVOID vKey)
{
	SendKeyPress(VK_ESCAPE);
	Sleep(menuPause);
	if ((DWORD)vKey)
		SendKeyPress((DWORD)vKey);
	SendKeyPress(VK_RETURN);
	return 0;
}

void hotkeyStart(DWORD vKey) { QueueUserWorkItem(hotkeyProc, (LPVOID)vKey, WT_EXECUTEDEFAULT); }

bool borderlessFullscreen = false;
void setBorderlessFullscreen(HWND hwnd)
{
	LONG lStyle = GetWindowLong(hwnd, GWL_STYLE);
	lStyle &= ~(WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MAXIMIZE | WS_MINIMIZE);
	SetWindowLong(hwnd, GWL_STYLE, lStyle);
	LONG lExStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
	lExStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_COMPOSITED | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_LAYERED | WS_EX_STATICEDGE | WS_EX_TOOLWINDOW | WS_EX_APPWINDOW);
	SetWindowLong(hwnd, GWL_EXSTYLE, lExStyle);

	HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
	MONITORINFO info;
	info.cbSize = sizeof(MONITORINFO);
	GetMonitorInfo(monitor, &info);
	int width = info.rcMonitor.right - info.rcMonitor.left;
	int height = info.rcMonitor.bottom - info.rcMonitor.top;
	SetWindowPos(hwnd, nullptr, info.rcMonitor.left, info.rcMonitor.top, width, height, SWP_NOSENDCHANGING | SWP_NOZORDER | SWP_NOOWNERZORDER);
}

BYTE **pSave = nullptr;
WNDPROC oWndProc, wndProcHandler = nullptr;
LRESULT CALLBACK HWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (msg == WM_SIZE && borderlessFullscreen)
		setBorderlessFullscreen(hwnd);

	if (wndProcHandler(hwnd, msg, wParam, lParam))
		return 0;
	if (!Hooks::hotkeysDisabled &&
		(msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN) &&
		(HIWORD(lParam) & KF_REPEAT) == 0 &&
		wParam < 0xFF && keys[wParam] != nullptr)
	{
		keys[wParam]();
		return 0;
	}
	return oWndProc(hwnd, msg, wParam, lParam);
}

}

namespace
{

// Only letters, digits and named keys are supported. Symbol keys (e.g. ; ' ß ü #) are left out
// on purpose: their virtual-key codes (VK_OEM_*) mean different keys on different layouts.
const pair<LPCSTR, WORD> keyNames[] =
{
	{ "none", 0xFF },
	{ "Space", VK_SPACE }, { "Tab", VK_TAB }, { "Enter", VK_RETURN }, { "Return", VK_RETURN },
	{ "Esc", VK_ESCAPE }, { "Escape", VK_ESCAPE }, { "Backspace", VK_BACK },
	{ "Insert", VK_INSERT }, { "Delete", VK_DELETE }, { "Home", VK_HOME }, { "End", VK_END },
	{ "PageUp", VK_PRIOR }, { "PageDown", VK_NEXT },
	{ "Up", VK_UP }, { "Down", VK_DOWN }, { "Left", VK_LEFT }, { "Right", VK_RIGHT },
	{ "Shift", VK_SHIFT }, { "Ctrl", VK_CONTROL }, { "Alt", VK_MENU },
	{ "Pause", VK_PAUSE }, { "CapsLock", VK_CAPITAL }, { "NumLock", VK_NUMLOCK }, { "ScrollLock", VK_SCROLL },
	{ "NumMultiply", VK_MULTIPLY }, { "NumAdd", VK_ADD }, { "NumSubtract", VK_SUBTRACT },
	{ "NumDecimal", VK_DECIMAL }, { "NumDivide", VK_DIVIDE },
};

// Parses a key name ("U", "5", "F2", "Num5", "PageUp", "none") or a numeric
// virtual-key code ("0x55"). Returns false if the value isn't recognized.
bool parseKey(LPCSTR str, WORD *key)
{
	size_t len = strlen(str);
	if (len == 1)
	{
		char c = (char)toupper((unsigned char)str[0]);
		if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
		{
			*key = c; // VK codes for letters/digits equal their uppercase ASCII value
			return true;
		}
		return false;
	}

	for (auto &name : keyNames)
		if (_stricmp(str, name.first) == 0)
		{
			*key = name.second;
			return true;
		}

	LPSTR end;
	if ((str[0] == 'F' || str[0] == 'f') && isdigit((unsigned char)str[1]))
	{
		long n = strtol(str + 1, &end, 10);
		if (*end == '\0' && n >= 1 && n <= 24)
		{
			*key = (WORD)(VK_F1 + n - 1);
			return true;
		}
		return false;
	}

	if (_strnicmp(str, "Num", 3) == 0 && isdigit((unsigned char)str[3]) && str[4] == '\0')
	{
		*key = (WORD)(VK_NUMPAD0 + str[3] - '0');
		return true;
	}

	// numeric virtual-key code, keeps older ini files working
	long n = strtol(str, &end, 0);
	if (end != str && *end == '\0' && n >= 0 && n <= 0xFF)
	{
		*key = (WORD)n;
		return true;
	}
	return false;
}

}

WORD Hooks::HotkeysGetKey(LPCSTR name, WORD defKey)
{
	LPCSTR value = config.getStr("hotkeys", name);
	WORD key;
	if (*value && parseKey(value, &key))
		return key;
	if (*value)
		LOG("Config: hotkeys->%s has unknown key \"%s\", using default (0x%X)\n", name, value, defKey);
	return defKey;
}

void Hooks::HotkeysAdd(LPCSTR name, WORD defKey, void(*func)())
{
	WORD key = HotkeysGetKey(name, defKey);
	if (key < 0xFF)
		keys[key] = func;
}

bool Hooks::hotkeysDisabled = false;

namespace
{

void renderHotkeysUI()
{
	if (ImGui::CollapsingHeader("Hotkeys"))
	{
		if (ImGui::InputScalar<DWORD>("Menu pause (ms)", &menuPause, 0, 5000, 50, 200.0f))
			config.setUInt("hotkeys", "menuPause", menuPause);
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("pause between ESC and the menu keys, increase if the menu doesn't open in time");
		if (ImGui::InputScalar<DWORD>("Key hold time (ms)", &keyHoldTime, 0, 1000, 10, 200.0f))
			config.setUInt("hotkeys", "keyHoldTime", keyHoldTime);
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("how long each simulated key is held, increase if the game misses key presses");
	}
}

}

void Hooks::HotkeysHandler(WNDPROC proc) { wndProcHandler = proc; }
void Hooks::Hotkeys()
{
	if (config.getBool("hotkeys", "enabled", false))
	{
		borderlessFullscreen = config.getBool("main", "borderlessFullscreen", false);
		menuPause = config.getUInt("hotkeys", "menuPause", 500);
		keyHoldTime = config.getUInt("hotkeys", "keyHoldTime", 50);
		InGameUIAdd(renderHotkeysUI);
		HotkeysAdd("keySave", VK_F5, []() { if (pSave && *pSave) (*pSave)[0x21AFD6] = 1; });
		HotkeysAdd("keyCheckpoint", VK_F9, []() { if (pSave && *pSave) (*pSave)[0x21AFD5] = 1; });
		HotkeysAdd("keyMap", 'M', []() { hotkeyStart(0); });
		HotkeysAdd("keyJournal", 'J', []() { hotkeyStart(VK_LEFT); });
		HotkeysAdd("keyEquipment", 'U', []() { hotkeyStart(VK_RIGHT); });
		HotkeysAdd("keyStatus", 'K', []() { hotkeyStart(VK_DOWN); });

		BYTE sig[] = { 0x83, 0xEC, 0x50,			//sub	esp, 50h
						0x53,						//push	ebx
						0x8B, 0x5C, 0x24, 0x58,		//mov	ebx, [esp+54h+hWnd]
						0x56,						//push	esi
						0x8B, 0x74, 0x24, 0x60 };	//mov	esi, [esp+58h+Msg]

		BYTE sig2[] = { 0x83, 0xEC, 0x50,			//sub	esp, 50h
						0x56,						//push	esi
						0x8B, 0x74, 0x24, 0x5C,		//mov	esi, [esp+54h+Msg]
						0x57,						//push	edi
						0x8B, 0x7C, 0x24, 0x5C };	//mov	edi, [esp+58h+hRecipient]

		BYTE *pOffset;
		if (FindSignature("Hotkeys1", sig, &pOffset) || FindSignature("Hotkeys2", sig2, &pOffset))
			CreateHook("Hotkeys", pOffset, (LPVOID)HWndProc, &oWndProc);

		BYTE sigSave[] = { 0x8B, 0x15, 0xCC, 0xCC, 0xCC, 0xCC,	//mov	edx, savePointer
							0x0F, 0x95, 0xC0,					//setnz	al
							0x83, 0xC9, 0xFF };					//or	ecx, 0FFFFFFFFh

		if (FindSignature("HotkeysSave", sigSave, &pOffset))
			pSave = (BYTE**)*(LPDWORD)(pOffset + 2);
	}
	else
		LOG("Hotkeys: disabled\n");
}
