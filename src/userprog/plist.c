#include <stddef.h>
#include <stdio.h>
#include "plist.h"
#include <stddef.h>

static struct process_info process_list[PLIST_SIZE];

struct lock lock_plist;


void plist_print()
{
    int num = 0;
    // Print table header
    printf("-----------------------------------------------------------------------------------------\n");
    printf("ProcessID\tProcess name\tParents ID\tStatus Code\tFree\tDone\tParents Done\n");
    printf("-----------------------------------------------------------------------------------------\n");
    lock_acquire(&lock_plist);
    for (int i = 0; i < PLIST_SIZE; ++i) 
    {
        if(!process_list[i].free)  
        {
            // Align values to table header
            printf("%5d\t%20s\t%5d\t%15d\t%13s\t%5s\t%9s\n",
                    process_list[i].pro_id,process_list[i].name, process_list[i].parent_id,
                    process_list[i].status_code,  (process_list[i].free) ? "true" : "false",
                (process_list[i].done) ? "true" : "false",
                (process_list[i].parent_done) ? "true" : "false");
                    
            num++;
        }
    }
    lock_release(&lock_plist);
    printf("-----------------------------------------------------------------------------------------\n");
    printf("Number of active processors: %d\n", num);
    printf("-----------------------------------------------------------------------------------------\n");
}

void plist_init(void) {
    for (int i = 0; i < PLIST_SIZE; i++) 
    {
        process_list[i].free = true;
    }
    lock_init(&lock_plist);
}

int plist_insert(int pros_id, char name[], int parent_id) {
    lock_acquire(&lock_plist);
    for(int i = 0; i < PLIST_SIZE;i++)
    {
    if(process_list[i].free)
    {
        process_list[i].pro_id = pros_id;
        strlcpy(process_list[i].name,name, NAME_SIZE);
        process_list[i].parent_id = parent_id;
        process_list[i].free = false;
        process_list[i].done = false;
        process_list[i].parent_done = false;
        sema_init(&process_list[i].sem , 0);
        process_list[i].status_code = -1;
        lock_release(&lock_plist);
        return process_list[i].pro_id;
        
    }
    }
    lock_release(&lock_plist);
    return -1; 

}

struct process_info* plist_find(int id) {
   
   lock_acquire(&lock_plist);
    for(int i = 0; i < PLIST_SIZE;i++)
    {
        if(process_list[i].pro_id == id && !process_list[i].free)
        {
            lock_release(&lock_plist);
            return &process_list[i];
                    
        }
    }
    lock_release(&lock_plist);
    return NULL;
}
struct process_info* check_parent(int id, int parent) {
   
   lock_acquire(&lock_plist);
    for(int i = 0; i < PLIST_SIZE;i++)
    {
        if(process_list[i].pro_id == id && !process_list[i].free)
        {
            if(process_list[i].parent_id == parent)
            {
            lock_release(&lock_plist);
            return &process_list[i];
            }
                    
        }
    }
    lock_release(&lock_plist);
    return NULL;
}
void orphan_children_remove(int parent) {
    
    struct process_info* parent_process = plist_find(parent);
    lock_acquire(&lock_plist);
    parent_process->done = true;
    if (parent_process != NULL) {
        for (int i = 0; i < PLIST_SIZE; i++) {
            if (process_list[i].parent_id == parent ) {
                process_list[i].parent_done = true;
            }
        }
    }
    lock_release(&lock_plist);
}
void purge(void)
{
    lock_acquire(&lock_plist);
   for(int i = 0; i < PLIST_SIZE; i++)
   {
      if(process_list[i].done && process_list[i].parent_done)
      {
        process_list[i].free = true;
      }
   }
   lock_release(&lock_plist);
}

