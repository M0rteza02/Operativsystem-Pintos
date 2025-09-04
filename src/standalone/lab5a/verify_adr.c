#include <stdlib.h>
#include "pagedir.h"
#include "thread.h"

/* verfy_*_lenght are intended to be used in a system call that accept
 * parameters containing suspisious (user mode) adresses. The
 * operating system (executng the system call in kernel mode) must not
 * be fooled into using (reading or writing) addresses not available
 * to the user mode process performing the system call.
 *
 * In pagedir.h you can find some supporting functions that will help
 * you dermining if a logic address can be translated into a physical
 * addrerss using the process pagetable. A single translation is
 * costly. Work out a way to perform as few translations as
 * possible.
 *
 * Recommended compilation command:
 *
 *  gcc -Wall -Wextra -std=gnu99 -pedantic -m32 -g pagedir.o verify_adr.c
 */
//#error Read comment above and then remove this line.

/* Verify all addresses from and including 'start' up to but excluding
 * (start+length). */

bool verify_fix_length(void *start, unsigned length) {
  // Combined check for null pointer and invalid length
 

  const void* end = (char*)start + length;
  int last_page = pg_no((char*)end - 1); // Calculate last page using end pointer

  for (int cur_page = pg_no(start); cur_page <= last_page; cur_page++) {
    void* page_addr = pagedir_get_page(thread_current()->pagedir, (void*)(cur_page * PGSIZE));
    if (!page_addr) {
      return false;
    }
  }

  return true;
}


bool verify_variable_length(char* start) {
  // 1. Check for null pointer
  
  char* starter = start;
  // 2. Validate starting address with page table
  void* page = pagedir_get_page(thread_current()->pagedir, (void*)starter);
    if (!page) {
      return false;
    }
  
  // 3. Loop and check for page changes and string end
  unsigned cur_page = pg_no(start);
  while (true) {
    if (cur_page != pg_no(starter)) {
      cur_page = pg_no(starter);
      void* page = pagedir_get_page(thread_current()->pagedir, (void*)starter);
    if (!page) {
      return false;
    }
    }
    if (is_end_of_string(starter)) {
    return true;}
    starter++;
  }

  // String is valid if loop completes
  return true;
}

/* Definition of test cases. */
struct test_case_t
{
  void* start;
  unsigned length;
};

#define TEST_CASE_COUNT 7

const struct test_case_t test_case[TEST_CASE_COUNT] =
{
  {(void*)100, 200}, /* one full page */
  {(void*)100, 100},
  {(void*)199, 102},
  {(void*)101, 98},
  {(void*)250, 190},
  {(void*)250, 200},
  {(void*)250, 210}
};

/* This main program will evalutate your solution. */
int main(int argc, char* argv[])
{
  int i;
  bool result;

  if ( argc == 2 )
  {
    simulator_set_pagefault_time( atoi(argv[1]) );
  }
  thread_init();

  /* Test the algorithm with a given intervall (a buffer). */
  for (i = 0; i < TEST_CASE_COUNT; ++i)
  {
    start_evaluate_algorithm(test_case[i].start, test_case[i].length);
    result = verify_fix_length(test_case[i].start, test_case[i].length);
    evaluate(result);
    end_evaluate_algorithm();
  }

  /* Test the algorithm with a C-string (start address with
   * terminating null-character).
   */
  for (i = 0; i < TEST_CASE_COUNT; ++i)
  {
    start_evaluate_algorithm(test_case[i].start, test_case[i].length);
    result = verify_variable_length(test_case[i].start);
    evaluate(result);
    end_evaluate_algorithm();
  }
  return 0;
}
