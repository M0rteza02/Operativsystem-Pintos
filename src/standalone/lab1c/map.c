#include "map.h"

void map_init(struct map* m)
{
  for(int i = 0; i < MAP_SIZE; i++)
  {
    m->content[i] = NULL;
  }
}
key_t map_insert(struct map* map, value_t v) {
    for (int i = 0; i < MAP_SIZE; i++) {
        if (map->content[i] == NULL) { 
            map->content[i] = v; 
            return i;
        }
    }
    
    return -1; 
}

value_t map_find(struct map* map, key_t k) {
    if( k  < 0 && k > MAP_SIZE)
      {
        return NULL; 
             // Return value associated with key if found
        }
    return map->content[k]; 
    // Return NULL if key is not found
}

value_t map_remove(struct map* m, key_t k)
{
  if( k  < 0 && k > MAP_SIZE)
  {
    return NULL;
  }
  value_t deleted_item = m->content[k];
  m->content[k] = NULL;
  return deleted_item;
  
}

void map_for_each(struct map* m,void (*exec)(key_t k, value_t v, int aux),int aux)
{
  for (int i = 0; i < MAP_SIZE; i++)
  {
    if(m->content[i] != NULL)
    {
      exec(i, m->content[i], aux);
    }
  }
}
void map_remove_if(struct map* m,bool (*cond)(key_t k, value_t v, int aux),int aux)
{
  for (int i = 0; i < MAP_SIZE; i++)
  {
    if(cond(i, m->content[i], aux))
    {
      map_remove(m,i);
    }
  }
}
