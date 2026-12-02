// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef DEBUG_H
#define DEBUG_H

#include <iostream>

#ifdef DEBUG
#define DEBUG_PRINT(x) std::clog<<"  DEBUG  "<<__FILE__<<":"<<__LINE__<<":"<<(x)<<std::endl
#else
#define DEBUG_PRINT(x)
#endif

#endif

