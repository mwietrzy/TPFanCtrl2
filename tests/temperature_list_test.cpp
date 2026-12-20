#include "../fancontrol/temperature_list.h"
#include <stdio.h>

static bool check(HWND list, int temp, bool fahrenheit, bool valid, const wchar_t* expected)
{
    if (!SetTemperatureListText(list, 0, temp, fahrenheit, valid)) return false;
    wchar_t result[32] = {};
    LVITEMW item = {};
    item.iSubItem = 2;
    item.pszText = result;
    item.cchTextMax = _countof(result);
    ::SendMessageW(list, LVM_GETITEMTEXTW, 0, (LPARAM)&item);
    return wcscmp(result, expected) == 0;
}

int main()
{
    INITCOMMONCONTROLSEX init = {sizeof(init), ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&init)) return 1;
    HWND parent = CreateWindowExA(0, "STATIC", "", WS_OVERLAPPED,
        0, 0, 200, 200, 0, 0, GetModuleHandleA(nullptr), nullptr);
    if (!parent) return 2;
    HWND list = CreateWindowExA(0, WC_LISTVIEWA, "", WS_CHILD | LVS_REPORT,
        0, 0, 180, 180, parent, nullptr, GetModuleHandleA(nullptr), nullptr);
    if (!list) { DestroyWindow(parent); return 3; }
    for (int i = 0; i < 3; ++i) {
        LVCOLUMNA col = {};
        col.mask = LVCF_WIDTH;
        col.cx = 50;
        if (SendMessageA(list, LVM_INSERTCOLUMNA, i, (LPARAM)&col) < 0) {
            DestroyWindow(parent); return 4;
        }
    }
    char label[] = "1";
    LVITEMA item = {};
    item.mask = LVIF_TEXT;
    item.pszText = label;
    if (SendMessageA(list, LVM_INSERTITEMA, 0, (LPARAM)&item) < 0) {
        DestroyWindow(parent); return 5;
    }
    bool ok = check(list, 57, false, true, L"57\u00B0C")
        && check(list, 66, false, true, L"66\u00B0C")
        && check(list, 20, true, true, L"68\u00B0F")
        && check(list, 0, false, false, L"n/a");
    DestroyWindow(parent);
    if (!ok) { fputs("Unicode ListView temperature round trip failed\n", stderr); return 6; }
    puts("Unicode ListView temperature round trip passed");
    return 0;
}
