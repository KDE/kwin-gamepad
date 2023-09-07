/*
    SPDX-FileCopyrightText: 2023 Aleix Pol Gonzalez <aleix.pol_gonzalez@mercedes-benz.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "gamepadinput.h"

namespace KWin
{

KWIN_EFFECT_FACTORY_SUPPORTED(GamePadInput,
                              "metadata.json",
                              return GamePadInput::supported();)

} // namespace KWin

#include "main.moc"
