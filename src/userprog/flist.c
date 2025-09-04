#include <stddef.h>

#include "flist.h"

#include <stddef.h>


void map_init(struct map* m) {
    //lock_init(&m->flist_lock);
    for(int i=0; i<=MAP_SIZE; i++)
    {
        m->content[i]= NULL; 
    }

}

key_t map_insert(struct map* m, value_t v) {

    key_t new_key = 2;
    while (new_key < MAP_SIZE && m->content[new_key] != NULL) {
        new_key++;
    }
    //lock_acquire(&m->flist_lock);
    if (new_key == MAP_SIZE) {
        //lock_release(&m->flist_lock);
        return -1; // Return -1 if map is full
    }

    m->content[new_key] = v; //insert value
   // lock_release(&m->flist_lock);
    return new_key; // Return the inserted key
}

value_t map_find(struct map* m, key_t k) {
    //lock_acquire(&m->flist_lock);
    if (k < 2 || k >= MAP_SIZE) {
        //lock_release(&m->flist_lock);
        return NULL; //invalid key 
    }
    //lock_release(&m->flist_lock);
    return m->content[k];
}

value_t map_remove(struct map* m, key_t k) {
    //lock_acquire(&m->flist_lock);
    if (k < 0 || k >= MAP_SIZE) {
        //lock_release(&m->flist_lock);
        return NULL; //invalid key 
    }

    value_t removed_value = m->content[k];

    m->content[k] = NULL;
    //lock_release(&m->flist_lock);
    return removed_value;
}

void map_for_each(struct map* m, void (*exec)(key_t k, value_t v, int aux), int aux) {
    //lock_acquire(&m->flist_lock);
    for (int i = 0; i < MAP_SIZE; ++i) {
        
        if (m->content[i] != NULL) {
            exec(i, m->content[i], aux);
        }
    }
//lock_release(&m->flist_lock);
}

void map_remove_if(struct map* m, bool (*cond)(key_t k, value_t v, int aux), int aux) {
    //lock_acquire(&m->flist_lock);
    for (int i = 0; i < MAP_SIZE; ++i) {
        
        if (m->content[i] != NULL && cond(i, m->content[i], aux)) {
            
            m->content[i] = NULL; // If condition is true, remove the element 
        }
    }
//lock_release(&m->flist_lock);
}
