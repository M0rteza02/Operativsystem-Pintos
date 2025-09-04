#ifndef _PLIST_H_
#define _PLIST_H_


/* Place functions to handle a running process here (process list).

   plist.h : Your function declarations and documentation.
   plist.c : Your implementation.

   The following is strongly recommended:

   - A function that given process inforamtion (up to you to create)
     inserts this in a list of running processes and return an integer
     that can be used to find the information later on.

   - A function that given an integer (obtained from above function)
     FIND the process information in the list. Should return some
     failure code if no process matching the integer is in the list.
     Or, optionally, several functions to access any information of a
     particular process that you currently need.

   - A function that given an integer REMOVE the process information
     from the list. Should only remove the information when no process
     or thread need it anymore, but must guarantee it is always
     removed EVENTUALLY.

   - A function that print the entire content of the list in a nice,
     clean, readable format.

 */
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "threads/synch.h"

#define PLIST_SIZE 128
#define NAME_SIZE 20





struct process_info
{
  char name[NAME_SIZE];
  int pro_id;
  int parent_id;
  struct semaphore sem;
  int status_code;
  bool parent_done;
  bool free;
  bool done;
};


void plist_init(void);
struct process_info* check_parent(int child, int parent);
int plist_insert(int pros_id, char name[], int parent_id);
struct process_info* plist_find(int id);
struct process_info* plist_remove(int id);
void orphan_children_remove(int parent);
void plist_print(void);
void purge(void);

#endif