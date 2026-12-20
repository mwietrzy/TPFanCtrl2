#pragma once
#include <windows.h>

// The app uses ANSI Win32 controls. Encode U+00B0 in the running process's
// ANSI code page, not in the compiler's execution character set (which may
// differ from the user's Windows code page, including UTF-8).
inline const char* TemperatureDegree()
{
    struct DegreeText {
        char text[8];
        DegreeText() {
            const wchar_t symbol[] = L"\u00B0";
            wchar_t roundTrip[2] = {};
            const int n = WideCharToMultiByte(CP_ACP, 0, symbol, -1,
                text, sizeof(text), nullptr, nullptr);
            if (!n || !MultiByteToWideChar(CP_ACP, 0, text, -1, roundTrip, 2)
                || roundTrip[0] != symbol[0] || roundTrip[1] != 0) {
                text[0] = ' ';
                text[1] = '\0';
            }
        }
    };
    static const DegreeText degree;
    return degree.text;
}
