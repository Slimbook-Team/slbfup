#include "comp.h"
#include "debug.h"

#include <archive.h>
#include <archive_entry.h>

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

int extract(const char* path)
{
	struct archive* in = archive_read_new();
	struct archive* out = archive_write_disk_new();
	struct archive_entry* entry;
	int hdr;
	
	archive_write_disk_set_options(out, ARCHIVE_EXTRACT_TIME);
	
	archive_read_support_format_tar(in);
	
	if(!path){
		DEBUG_PRINT("path not provided..");
		return EXTRACT_STATUS_ERR;
	}
	while(1){
		hdr = archive_read_next_header(in, &entry);
		
		if(hdr == ARCHIVE_EOF)
			break;
		if(hdr != ARCHIVE_OK){
			DEBUG_PRINT("err @ read..");
			return EXTRACT_STATUS_ERR;
		}
		
		hdr = archive_write_header(out, entry);
		
		if(hdr == ARCHIVE_OK){
			hdr = _write_extract(in, out);
			
			if(hdr !=  ARCHIVE_OK){
				DEBUG_PRINT("err @ extract..");
				return EXTRACT_STATUS_ERR;
			}
			
			hdr = archive_write_finish_entry(out);
			
			if(hdr != ARCHIVE_OK){
				DEBUG_PRINT("err @ extract write..");
				return EXTRACT_STATUS_ERR;
			}
		}
	}
	
	archive_read_close(in);
	archive_read_free(in);
	archive_write_close(out);
	archive_write_free(out);
	
	return ARCHIVE_OK;
}
