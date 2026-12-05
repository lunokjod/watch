// SPDX-FileCopyrightText: 2026 Norulab
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <stddef.h>

// The title sits above the grid. The always-on switch starts at y = 180.
struct WatchfaceTile {
    enum { width = 80, height = 74 };
    int x;
    int y;

    static WatchfaceTile at(size_t index, size_t count) {
        const int row = index / 3;
        const int remaining = count - row * 3;
        const int columns = remaining < 3 ? remaining : 3;
        return {(3 - columns) * width / 2 + int(index % 3) * width, 30 + row * height};
    }

    bool contains(int px, int py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }
};
