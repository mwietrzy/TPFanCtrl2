#pragma once
#include <windows.h>
#include <commctrl.h>
#include <wchar.h>

// Explicit wide message: the ListView may perform ANSI conversions using
// a different code page than other controls on a UTF-8 Windows system.
inline bool SetTemperatureListText(HWND list, int index, int temp, bool fahrenheit, bool valid)
{
    wchar_t text[32] = {};
    if (!valid)
        wcscpy_s(text, _countof(text), L"n/a");
    else if (fahrenheit)
        swprintf_s(text, _countof(text), L"%d\u00B0F", temp * 9 / 5 + 32);
    else
        swprintf_s(text, _countof(text), L"%d\u00B0C", temp);
    LVITEMW item = {};
    item.iSubItem = 2;
    item.pszText = text;
    return ::SendMessageW(list, LVM_SETITEMTEXTW, (WPARAM)index, (LPARAM)&item) != FALSE;
}
