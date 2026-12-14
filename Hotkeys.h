#pragma once

#include "stdafx.h"

namespace Hooks
{
	void Hotkeys();
	void HotkeysHandler(WNDPROC proc);
	void HotkeysAdd(LPCSTR name, WORD defVal, void(*func)());
	// Reads a key from the [hotkeys] section. Returns 0xFF if disabled ("none").
	WORD HotkeysGetKey(LPCSTR name, WORD defKey);
	// When set, all hotkeys registered via HotkeysAdd are ignored (the UI toggle key is unaffected).
	extern bool hotkeysDisabled;
}
