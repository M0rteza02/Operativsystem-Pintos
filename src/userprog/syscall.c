#include <stdio.h>
#include <syscall-nr.h>
#include "userprog/syscall.h"
#include "threads/interrupt.h"
#include "threads/thread.h"

/* header files you probably need, they are not used yet */
#include <string.h>
#include "filesys/filesys.h"
#include "filesys/file.h"
#include "threads/vaddr.h"
#include "threads/init.h"
#include "userprog/pagedir.h"
#include "userprog/process.h"
#include "devices/input.h"
#include <stdlib.h>

#include "flist.h"
#include "plist.h"
#include "devices/timer.h"

#define STDIN_FILENO 0
#define STDOUT_FILENO 1

static void syscall_handler (struct intr_frame *);
static
bool verify_fix_length(void *start, unsigned length) {

  const void* end = (char*)start + length;
  int last_page = pg_no((char*)end - 1); // Calculate last page using end pointer
 if(is_kernel_vaddr(start) || is_kernel_vaddr(start + (length -1)))
 {
  return false;
 }
  for (int cur_page = pg_no(start); cur_page <= last_page; cur_page++) {
   
    void* page_addr = pagedir_get_page(thread_current()->pagedir, (void*)(cur_page * PGSIZE));
    if (!page_addr) {
      return false;
    }
  }

  return true;
}
static
bool verify_variable_length(char* start) {
  char* starter = start;
  
  void* page = pagedir_get_page(thread_current()->pagedir, (void*)starter);
    if (!page) {
      return false;
    }
  
  if(is_kernel_vaddr(starter))
 {
  return false;
 }
  unsigned cur_page = pg_no(start);
  while (true) {
    if (cur_page != pg_no(starter)) {
      cur_page = pg_no(starter);
    if(is_kernel_vaddr(starter))
    {
      return false;
    }
      void* page = pagedir_get_page(thread_current()->pagedir, (void*)starter);
    if (!page) {
      return false;
    }
    }
    
    if (*starter == '\0') 
    {
    return true;
    }
    starter++;
  }

  // String is valid if loop completes
  return true;
}
void
syscall_init (void)
{
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}
static int
sys_read(int fd, void *buffer, unsigned length){
  if (fd == STDOUT_FILENO)
  {
    return -1;
  }
  if(fd == STDIN_FILENO) {
    char *buf = (char*)buffer; //pointer to buffer
    for(unsigned int i = 0; i < length; i++) {
      char c = input_getc();
      
      if (c == '\r') {
        buf[i] = '\n';
      }
      else {
        buf[i] = c;  //store char in buffer
        putbuf(&buf[i], 1);  //print char
      }
    }
    return length;
  }
  if(fd >= 2 || fd <= MAP_SIZE)
  {
    struct file* file_name = map_find(&(thread_current()->filemap), fd);
    if(file_name == NULL)
      {
        return -1;
      }
    return file_read(file_name, buffer, length);
  }
  return -1; 
}
static int
sys_write(int fd, const char* buffer, unsigned length) {
  if (fd == STDIN_FILENO )
  {
    return -1;
  }
  if(fd == STDOUT_FILENO) {
    putbuf(buffer, length);
    return length;
  }
  if(fd >= 2 || fd <= MAP_SIZE)
  {
    struct file* file_name = map_find(&(thread_current()->filemap), fd);
    if(file_name == NULL)
      {
        return -1;
      }
    
    return file_write(file_name, buffer, length);
  }
  return -1; 
}
static int
sys_filesize(int fd)
{
    struct file *file = map_find(&(thread_current()->filemap), fd);  
        
        if (file == NULL) {
        return -1;
    }
    return file_length(file);
}
static bool
sys_seek(int fd, unsigned position)
{
 struct file *file = map_find(&(thread_current()->filemap), fd);
       
    if (file == NULL) {
        return -1;
    }
    if(position <= (unsigned)file_length(file))
    file_seek(file, position); 
    return true;
}
static unsigned
sys_tell(int fd){

    struct file *file = map_find(&(thread_current()->filemap), fd); 

    if (file == NULL) {
        return -1;
        
    }

   return file_tell(file); 
}
static int
sys_open(const char* name)
{
   struct file* file = filesys_open(name);

      if(file == NULL) 
      {
        return -1;
      }

      return map_insert(&(thread_current()->filemap), file);
}
static bool
sys_close(int fd)
{
  struct file* file = map_remove(&(thread_current()->filemap), fd);

  if(file == NULL)
    {
        return false;
        
    }
  filesys_close(file);
  return true;
}
/* This array defined the number of arguments each syscall expects.
   For example, if you want to find out the number of arguments for
   the read system call you shall write:

   int sys_read_arg_count = argc[ SYS_READ ];

   All system calls have a name such as SYS_READ defined as an enum
   type, see `lib/syscall-nr.h'. Use them instead of numbers.
 */
const int argc[] = {
  /* basic calls */
  0, 1, 1, 1, 2, 1, 1, 1, 3, 3, 2, 1, 1,
  /* not implemented */
  2, 1,    1, 1, 2, 1, 1,
  /* extended, you may need to change the order of these two (plist, sleep) */
  0, 1
};


static void
syscall_handler (struct intr_frame *f)
{
  int32_t* esp = (int32_t*)f->esp;
  
  if (!verify_fix_length((void*)esp, sizeof(*esp)))
  {
   thread_exit();
  }

  if (esp[0] < 0 || esp[0] > SYS_NUMBER_OF_CALLS)
  {
    thread_exit();
  }

  // Verify arguments
  if (!verify_fix_length((void*)esp, sizeof(*esp) * (argc[esp[0]]+ 1))) {
    thread_exit();
  }


  switch (*esp)
  {
    case SYS_HALT: 
    power_off();
    break;

  case SYS_EXIT:
    process_exit(esp[1]);
    thread_exit();
    break;

    case SYS_READ: 
      if(!verify_fix_length((void*)esp[2], esp[3]))
      {
        thread_exit();
      }
      f->eax = sys_read(esp[1],(void*) esp[2], esp[3]);
      break;
    
    case SYS_WRITE:
      if(!verify_fix_length((void*)esp[2], esp[3]))
      {
        thread_exit();
      }
      f->eax = sys_write(esp[1], (void*)esp[2], esp[3]);
      break;

      case SYS_CREATE:
    {
      if(!verify_variable_length((void*)esp[1]))
      {
        thread_exit();
      }
      f->eax = filesys_create((char*)esp[1], esp[2]);
      break;
    }
    case SYS_REMOVE:
    {
      if(!verify_variable_length((void*)esp[1]))
      {
        thread_exit();
      }
      f->eax = filesys_remove((char*)esp[1]);
      break;
    }

    case SYS_OPEN:
    {
      if(!verify_variable_length((void*)esp[1]))
      {
        thread_exit();
      }
      f->eax = sys_open((char*)esp[1]);
      break;
    }

    case SYS_CLOSE: {

      if(!sys_close(esp[1]))
      {
         f->eax = -1;
        
      }
      break;
      
    }

    case SYS_FILESIZE: {
      
      f->eax = sys_filesize(esp[1]); 
      break;
    }

    case SYS_SEEK: {
      if(!sys_seek(esp[1], esp[2]))
      {
        f->eax = -1;
      }
    break;
    }

    case SYS_TELL: {
     
    f->eax = sys_tell(esp[1]);
    break;
    }
    case SYS_EXEC:{
      if(!verify_variable_length((void*)esp[1]))
      {
        thread_exit();
      }
      f->eax = process_execute((char*)esp[1]);
      break;

    }
    case SYS_WAIT:{

      f ->eax = process_wait(esp[1]);
      break;
    

    }
    case SYS_PLIST:
    {
      plist_print();
      break;

    }
    case SYS_SLEEP:
    {
      int sleep_time = esp[1];
      timer_msleep(sleep_time);
      break;
    }
    default:
    {
      printf ("Executed an unknown system call!\n");

      printf ("Stack top + 0: %d\n", esp[0]);
      printf ("Stack top + 1: %d\n", esp[1]);

      thread_exit ();
    }
  }
}
