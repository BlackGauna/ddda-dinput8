#pragma once

#include "stdafx.h"

namespace Hooks
{
	void Hotkeys();
	void HotkeysHandler(WNDPROC proc);
	void HotkeysAdd(LPCSTR name, WORD defVal, void(*func)());
	// When set, all hotkeys registered via HotkeysAdd are ignored (the UI toggle key is unaffected).
	extern bool hotkeysDisabled;
}
