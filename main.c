#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#define CAPACITY 3


typedef struct Node
{
  void *data;
  struct Node *next;
  struct Node *prev;
}Node;


typedef struct Hash
{
  int index;
  Node *node;
  struct Hash *next;
}Hash;


typedef struct Cache
{
  Hash *nodes[CAPACITY];
}Cache;


Node *head = NULL;
Node *tail = NULL;
int cached_nodes = 0;


size_t hash_index(const void *data)
{
  return ((uintptr_t)data >> 4) % CAPACITY;
}


Hash* indexing(Node *node)
{
  Hash *indexed_node = malloc(sizeof(Hash));
  indexed_node->index = hash_index(node->data);
  indexed_node->node = node;
  return indexed_node;
}


void collision_handle(Cache *cache, Hash *indexed_node)
{
  indexed_node->next = cache->nodes[indexed_node->index];
  cache->nodes[indexed_node->index] = indexed_node;
}


Hash** search(Cache *cache, void *data)
{
  Hash **result = &cache->nodes[hash_index(data)];
  while (*result != NULL && (*result)->node->data != data)
  {
    result = &(*result)->next;  
  }
  return result;
}


void evict_tail(Cache *cache)
{
  if (cached_nodes >= CAPACITY)
  {
    Node *old_tail = tail;
    tail = tail->prev;
    if (tail != NULL)
    {
     tail->next = NULL;
    }
    else
    {
     head = NULL;
    }
    Hash **indexed_tail = search(cache, old_tail->data);
    if(indexed_tail != NULL)
    {
      Hash *trash = *indexed_tail;
      *indexed_tail = trash->next;
      free(trash);
    }
    free(old_tail);
    cached_nodes--;
  }
}


Hash* put(Cache *cache, void *data)
{
  if (data != NULL)
  {
    Node *node = malloc(sizeof(Node));
    node->data = data;
    node->next = head;
    node->prev = NULL;

    if (head != NULL)
    {
      head->prev = node;
    }
    head = node;

    if (tail == NULL)
    {
      tail = node;
    }
  
    evict_tail(cache);
    Hash *indexed_node = indexing(node);
    collision_handle(cache, indexed_node);
    cached_nodes++;
    return indexed_node;
  }
  return NULL;
}


void reordenation(Hash *result)
{
  if(result->node != head)
  {
    Node *result_next_node = result->node->next;
    Node *result_prev_node = result->node->prev;   

    if (result_next_node != NULL)
    {
      result_next_node->prev = result_prev_node;
    }
    if (result_prev_node != NULL)
    {
      result_prev_node->next = result_next_node;
    }

    if (result->node == tail)
    {
      tail = result->node->prev;
    }
    result->node->prev = NULL;
    result->node->next = head;
    head->prev = result->node;
    head = result->node;
  }  
}


void* get(Cache *cache, void *data)
{
  Hash **result = search(cache, data);
  if (*result == NULL) return NULL;
  reordenation(*result);
  return (*result)->node->data;
}


void* update(Cache *cache, void *old_data, void *new_data)
{
  Hash **result = search(cache, old_data);
  reordenation(*result);
  free((*result)->node);
  free(*result);
  *result = put(cache, new_data);
  return (*result)->node->data;
}


void peek()
{
  printf("======CACHE======\n");
  Node *current_node = NULL;
  for (int i=0; i<CAPACITY; i++)
  {
    if (current_node == NULL)
    {
      current_node=head;
      printf("%p\n", current_node->data);
    }

    if (current_node->next != NULL)
    {
      current_node = current_node->next;
      printf("%p\n", current_node->data);
    }
  }
  printf("=================\n");
}


int main (int argc, char *argv[])
{
  Cache *cache = malloc(sizeof(Cache));

  put(cache, &argv[1]);
  put(cache, &argv[2]);
  put(cache, &argv[3]);
  peek();
  get(cache, &argv[1]);
  peek();
  
  free(cache);
  return 0;
}
