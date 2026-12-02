// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef COMP_H
#define COMP_H

typedef enum EXTRACT_STATUS{
	EXTRACT_STATUS_ERR, //general, find usage to specify
	EXTRACT_STATUS_OK,
}EXTRACT_STATUS;

int extract(char* path, char* slug);

#endif
