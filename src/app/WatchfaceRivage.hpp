// SPDX-FileCopyrightText: 2026 Norulab
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "../system/Application.hpp"

class WatchfaceRivage final : public LunokIoTApplication {
public:
    WatchfaceRivage();
    const char *AppName() override { return "Rivage"; }
    const bool isWatchface() override { return true; }
    const bool mustShowAsTask() override { return false; }
    bool Tick() override;

private:
    ActiveRect menu;
    int lastMinute = -1;
    int lastDate = -1;
};
