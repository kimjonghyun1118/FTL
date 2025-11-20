#include "header.h"
#include "garbage_collection.h"
#include "nand_command.h"


void GarbageCollection( int selected_victim){


	uint i,j;
	uint victim_block=-1, garbage_type=1, flag = 0;
	
	if(selected_victim==-1){ // if selected victim is not set
		for(i=0;i<NUM_OF_LOG_BLOCK;i++){
			if(ftl_log->Blk_Table[i].is_free != BLOCK_FREE)
				victim_block = i;
		}
	}
	else{
		victim_block = selected_victim;
	}



	if(garbage_type == 1){
		//full block merge
			
			uint free_log_block, LBA = ftl_log->Blk_Table[victim_block].data_block_address;
			char temp_data[5];
			int min=99999999;



			for(i=0; i<NUM_OF_LOG_BLOCK; i++){
				if(ftl_log->Blk_Table[i].is_free == BLOCK_FREE){
					free_log_block = i; 
				}
			}




			for(i=0; i<PAGE_PER_BLOCK; i++){ 
				flag=0;
				for(j=0; j<ftl_log->Blk_Table[victim_block].top_page; j++){ // Check log block, Valid page?
					if(ftl_log->Blk_Table[victim_block].page[j].page_num == i
						&& ftl_log->Blk_Table[victim_block].page[j].state == PAGE_VALID){
							//i th Valid page in log block
							flag=1;
							NAND_Command(NAND_READ, ftl_log->Blk_Table[victim_block].pba, j, (char*)temp_data);
							temp_data[4]='\0';
							

							NAND_Command(NAND_PROGRAM, ftl_log->Blk_Table[free_log_block].pba, i, (char*)temp_data); // write the new data
	
							break;
					}
				}
				if(flag == 0){ // If not, valid data is in data block
					
					NAND_Command(NAND_READ, ftl->Blk_Table[LBA].pba, i, (char*)temp_data);
					temp_data[4]='\0';


					NAND_Command(NAND_PROGRAM, ftl_log->Blk_Table[free_log_block].pba, i, (char*)temp_data); // write the new data

				}
			}
			uint temp_addr = ftl->Blk_Table[LBA].pba;
			ftl->Blk_Table[LBA].pba = ftl_log->Blk_Table[free_log_block].pba;
			ftl_log->Blk_Table[free_log_block].pba = temp_addr;
			// Change Merged block to data block

			ftl->Blk_Table[LBA].has_log_block = 0;
			ftl->Blk_Table[LBA].log_block_address = 0;
			ftl->Blk_Table[LBA].num_invalid_page = 0;
			ftl->Blk_Table[LBA].top_page = PAGE_PER_BLOCK;
			ftl->Blk_Table[LBA].is_free = BLOCK_VALID;
			//initiation

			erase_Block(victim_block);
			erase_Block(free_log_block);
			number_of_free_block ++;
			

	}

}


void erase_Block(uint block){
	 // erase
	
	free(ftl_log->Blk_Table[block].page);
	ftl_log->Blk_Table[block].is_free = BLOCK_FREE;
	ftl_log->Blk_Table[block].num_invalid_page = 0;
	ftl_log->Blk_Table[block].top_page = 0;
	ftl_log->Blk_Table[block].page = NULL;
	ftl_log->Blk_Table[block].data_block_address = 0;
	ftl_log->Blk_Table[block].num_free_page = PAGE_PER_BLOCK;
	// Initialize

	NAND_Command(NAND_ERASE, ftl_log->Blk_Table[block].pba, 0, 0);
	
}

