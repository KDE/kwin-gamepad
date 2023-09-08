/*
    SPDX-FileCopyrightText: 2023 Aleix Pol Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <libkwineffects/kwineffects.h>

namespace KWin
{
class EvdevController;
class InputFdManagerV1Interface;

class GamePadInput : public Effect
{
    Q_OBJECT

public:
    explicit GamePadInput();
    static bool supported() {
        return effects->waylandDisplay();
    }

private:
    InputFdManagerV1Interface *const m_interfaceInputFd;
};

} // namespace KWin
