/*
 * Copyright (C) 2015 The CyanogenMod Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __unused
#define __unused  __attribute__((__unused__))
#endif

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

static int diag_fd = -2;
static int diag_n;

static void diag(const char *what, int val)
{
	char buf[160];
	int n;
	if (diag_fd == -2) {
		diag_fd = open("/data/local/tmp/shim.log", O_WRONLY | O_CREAT |
			O_APPEND, 0644);
		if (diag_fd < 0)
			diag_fd = -1;
	}
	if (diag_fd < 0)
		return;

	if (diag_n++ > 40)
		return;
	n = snprintf(buf, sizeof(buf), "SHIM %s = %d (0x%x)\n", what, val,
		(unsigned)val);
	if (n > 0)
		write(diag_fd, buf, n);
}

signed int __htclog_read_masks(char *buf __unused, signed int len __unused)
{
	diag("read_masks", 255);
	return 255;
}

int __htclog_init_mask(const char *a1 __unused, unsigned int a2 __unused, int a3 __unused)
{
	diag("init_mask", 255);
	return 255;
}

int __htclog_print_private(int a1 __unused, const char *a2 __unused, const char *fmt __unused, ...)
{
	return 255;
}
