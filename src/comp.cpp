// SPDX-FileCopyrightText: 2026 Slimbook. <dev@slimbook.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "comp.h"
#include "debug.h"

#include <archive.h>
#include <archive_entry.h>

#include <cstring>

static int _write_extract(struct archive* in, struct archive* out)
{
	int hdr;
	const void* buf;
	size_t size;
	long int off;

	while(1){
		hdr = archive_read_data_block(in, &buf, &size, &off);
		
		if(hdr == ARCHIVE_EOF)
			return ARCHIVE_OK;
		if(hdr != ARCHIVE_OK)
			return hdr;
		
		hdr = archive_write_data_block(out, buf, size, off);
		
		if(hdr != ARCHIVE_OK)
			return hdr;
	}
}

#define CLEANUP(in, out, status) \
	do{\
	__extract_cleanup(in, out);\
	return status;\
	}while(0)\

static void __extract_cleanup(struct archive* in, struct archive* out){
	archive_read_close(in);
	archive_read_free(in);
	archive_write_close(out);
	archive_write_free(out);
}

int extract(char* path, char* slug)
{
	struct archive* in = archive_read_new();
	struct archive* out = archive_write_disk_new();
	struct archive_entry* entry;
	int hdr;
	std::string outdir;
	
	archive_write_disk_set_options(out, ARCHIVE_EXTRACT_TIME);
	
	archive_read_support_format_tar(in);
	archive_read_support_filter_gzip(in);
	
	if(!path){
		DEBUG_PRINT("path not provided..");
		CLEANUP(in, out, EXTRACT_STATUS_ERR);
	}
	
	hdr = archive_read_open_filename(in, path, 10240);
	
	if(hdr != ARCHIVE_OK){
		DEBUG_PRINT("err @ read..");
		DEBUG_PRINT(archive_error_string(in));
		CLEANUP(in, out, EXTRACT_STATUS_ERR);

	}
	while(1){
		const char* name;
		
		hdr = archive_read_next_header(in, &entry);	
		name = archive_entry_pathname(entry);
		
		if(!name)
			CLEANUP(in, out, EXTRACT_STATUS_ERR);
		
		outdir = "/tmp/";
		outdir += slug;
		outdir += "/";
		outdir += name;
		
		archive_entry_set_pathname(entry, outdir.data());

		if(hdr == ARCHIVE_EOF)
			break;
		if(hdr != ARCHIVE_OK){
			DEBUG_PRINT("err @ read..");
			DEBUG_PRINT(archive_error_string(in));
			CLEANUP(in, out, EXTRACT_STATUS_ERR);
		}
		
		hdr = archive_write_header(out, entry);
		
		if(hdr == ARCHIVE_OK){
			hdr = _write_extract(in, out);
			
			if(hdr !=  ARCHIVE_OK){
				DEBUG_PRINT("err @ extract..");
				DEBUG_PRINT(archive_error_string(in));
				CLEANUP(in, out, EXTRACT_STATUS_ERR);
			}
			
			hdr = archive_write_finish_entry(out);
			
			if(hdr != ARCHIVE_OK){
				DEBUG_PRINT("err @ extract write..");
					DEBUG_PRINT(archive_error_string(in));
				CLEANUP(in, out, EXTRACT_STATUS_ERR);
			}
		}
		
	}
	
	CLEANUP(in, out, ARCHIVE_OK);
}
