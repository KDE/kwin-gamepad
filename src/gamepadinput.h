/*
    SPDX-FileCopyrightText: 2023 Aleix Pol Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once
#include "qglobal.h"

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
#include <kwineffects.h>
#else
#include <plugin.h>
#endif

namespace KWin
{
class EvdevController;
class InputFdManagerV1Interface;

class GamePadInput : public Plugin
{
    Q_OBJECT

public:
    explicit GamePadInput();

private:
    InputFdManagerV1Interface *const m_interfaceInputFd;
};

} // namespace KWin
