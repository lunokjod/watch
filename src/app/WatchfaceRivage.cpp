// SPDX-FileCopyrightText: 2026 Norulab
// SPDX-License-Identifier: GPL-3.0-or-later

#include "WatchfaceRivage.hpp"
#include "LuIMainMenu.hpp"
#include "../lunokIoT.hpp"
#include "rivage/RivageArt.hpp"
#include <time.h>

namespace {
// Each run contains a horizontal length and a big-endian RGB565 colour.
void paint(TFT_eSprite &canvas, const RivageArt::Image &image, int left, int top) {
    const uint8_t *run = image.runs;
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; run += 3) {
            const int length = run[0];
            const uint16_t color = (uint16_t(run[1]) << 8) | run[2];
            canvas.drawFastHLine(left + x, top + y, length, color);
            x += length;
        }
    }
}

void paintField(TFT_eSprite &canvas, const RivageArt::Image *glyphs, int first, int second, int y) {
    const int digits[] = {first / 10, first % 10, 10, second / 10, second % 10};
    const int fieldWidth = glyphs[0].width * 4 + glyphs[10].width;
    int left = (240 - fieldWidth) / 2;
    for (int index : digits) {
        paint(canvas, glyphs[index], left, y);
        left += glyphs[index].width;
    }
}
}

WatchfaceRivage::WatchfaceRivage()
    : menu(160, 160, 80, 80, [](void *) { LaunchApplication(new LuIMainMenuApplication()); }) {}

bool WatchfaceRivage::Tick() {
    menu.Interact(touched, touchX, touchY);
    const time_t now = time(nullptr);
    struct tm local{};
    if (!canvas || !localtime_r(&now, &local)) return false;

    const bool redraw = lastMinute < 0 || dirty;
    const int minute = local.tm_hour * 60 + local.tm_min;
    const int date = local.tm_mon * 32 + local.tm_mday;
    if (!redraw && minute == lastMinute && date == lastDate) return false;
    if (redraw) paint(*canvas, RivageArt::background, 0, 0);
    if (redraw || minute != lastMinute) paintField(*canvas, RivageArt::timeDigits, local.tm_hour, local.tm_min, 109);
    if (redraw || date != lastDate) paintField(*canvas, RivageArt::dateDigits, local.tm_mday, local.tm_mon + 1, 165);
    lastMinute = minute;
    lastDate = date;
    dirty = false;
    return true;
}
