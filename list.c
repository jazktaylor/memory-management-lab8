// list/list.c
// 
// Implementation for linked list.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() { 
  list_t* list = malloc(sizeof(list_t));

  if (list == NULL) {
    return NULL; 
  }

  list->head = NULL;
  return list; 
}

node_t *node_alloc(block_t *blk) {   
  node_t* node = malloc(sizeof(node_t));

  if (node == NULL) {
    return NULL;
  }

  node->next = NULL;
  node->blk = blk;
  return node; 
}

void list_free(list_t *l){
  if (l == NULL) {
    return;
  }

  node_t *current = l->head;

  while (current != NULL) {
    node_t *next = current->next;

    free(current->blk);
    free(current);

    current = next;
  }
  
  free(l);
}

void node_free(node_t *node){
  free(node);
  return;
}

void list_print(list_t *l) {
  node_t *current = l->head;
  block_t *b;
  
  if (current == NULL){
    printf("list is empty\n");
  }
  while (current != NULL){
    b = current->blk;
    printf("PID=%d START:%d END:%d", b->pid, b->start, b->end);
    current = current->next;
  }
}

int list_length(list_t *l) { 
  node_t *current = l->head;
  int i = 0;
  while (current != NULL){
    i++;
    current = current->next;
  }
  
  return i; 
}

void list_add_to_back(list_t *l, block_t *blk){  
  node_t* newNode = node_alloc(blk);
  newNode->next = NULL;
  if(l->head == NULL){
    l->head = newNode;
  }
  else{
    node_t *current = l->head;
    while(current->next != NULL){
      current = current->next;
    }
    current->next = newNode;
  }
}

void list_add_to_front(list_t *l, block_t *blk){  
  node_t* newNode = node_alloc(blk);
 
  newNode->next = l->head;
  l->head = newNode;
}

void list_add_at_index(list_t *l, block_t *blk, int index){

  // Check for invalid list or index
  if (l == NULL || index < 0) {
    return;
  }

  node_t *newNode = node_alloc(blk);

  // Insert at the beginning
  if (index == 0) {
    newNode->next = l->head;
    l->head = newNode;
    return;
  }

  // Find the node immediately before the insertion position 
  node_t *current = l->head;

  for (int i = 0; i < index - 1 && current != NULL; i++) {
    current = current->next;
  }

  // Index is out of bounds
  if (current == NULL) {
    free(newNode);
    return;
  }

  // Insert the new node
  newNode->next = current->next;
  current->next = newNode;
}

void list_add_ascending_by_address(list_t *l, block_t *newblk){
  node_t *newNode = node_alloc(newblk);
  node_t *current = l->head;
  node_t *prev = NULL;

  // Empty list or nre block belongs at the front 
  if (current == NULL|| newblk->start < current->blk->start) {
    newNode->next = l->head;
    l->head = newNode;
    return;
  }

  // Find the correct position
  while (current != NULL&& current->blk->start <= newblk->start) {
    prev = current;
    current = current->next;
  }

  //Insert between prev and current
  newNode->next = current;
  prev->next = newNode;
}


void list_add_ascending_by_blocksize(list_t *l, block_t *newblk){
  node_t *newNode = node_alloc(newblk);
  node_t *current = l->head;
  node_t *prev = NULL;

  int newSize = newblk->end - newblk->start + 1;

  // Empty list or new block is smaller than the first block
  if (current == NULL || newSize < current->blk->end - current->blk->start + 1) {
    newNode->next = l->head;
    l->head = newNode;
    return;
  }

  // Find the correct position 
  while (current != NULL && newSize >= current->blk->end - current->blk->start + 1) {
    prev = current;
    current = current->next;
  }

  newNode->next = current;
  prev->next = newNode;
}  


void list_add_descending_by_blocksize(list_t *l, block_t *blk){
  node_t *newNode = node_alloc(blk);
  node_t *current = l->head;
  node_t *prev = NULL;

  int newSize = blk->end - blk->start + 1;

  // Empty list or new block is larger than the first block 
  if (current == NULL || newSize > current->blk->end - current->blk->start + 1) {
    newNode->next = l->head;
    l->head = newNode;
    return;
  }

  // Find the correct position
  while (current != NULL && newSize <= current ->blk->end - current->blk->start + 1) {
    prev = current;
    current = current->next;
  }

  newNode->next = current;
  prev->next = newNode;
}

void list_coalese_nodes(list_t *l){ 
  if (l == NULL || l->head == NULL) {
    return;
  }

  node_t *prev = l->head;
  node_t *current = prev->next;
  
  while (current != NULL) {

    // Check whether the two blocks are physically adjacent
    if (prev->blk->end + 1 == current->blk->start) {

      // Extend the previous block
      prev->blk->end = current->blk->end;

      // Remove current from the linked list
      prev->next = current->next;

      // Free the merged block and its node
      free(current->blk);
      node_free(current);

      // Continue checking against the same previous node
      current = prev->next;
    }
    else {

      // Blocks are not adjacent; move forward
      prev = current; 
      current = current->next;
    }
  }
}

block_t* list_remove_from_back(list_t *l){
  if (l->head == NULL) {
    return NULL;
  }

  node_t *current = l->head;
  node_t *prev = NULL;

  // Find the last node
  while (current->next != NULL) {
    prev = current;
    current = current->next;
  }

  block_t *value = current->blk;

  // Update the list
  if (prev == NULL) {
    l->head = NULL;
  }
  else {
    prev->next = NULL;
  }

  node_free(current);

  return value;
}

block_t* list_get_from_front(list_t *l) {
  block_t *value = NULL;
  if(l->head == NULL){
    return value;
  }
  else{
    node_t *current = l->head;
    value = current->blk;
  }
  return value; 
}


block_t* list_remove_from_front(list_t *l) { 
  block_t *value = NULL;
  if(l->head == NULL){
    return value;
  }
  else{
    node_t *current = l->head;
    value = current->blk;
    l->head = l->head->next;
    node_free(current);
  }
  return value; 
}

block_t* list_remove_at_index(list_t *l, int index) { 
  if (l == NULL|| l->head == NULL || index < 0) {
    return NULL;
  }

  // Remove the first node
  if (index == 0) {
    return list_remove_from_front(l);
  }

  node_t *current = l->head;
  node_t *prev = NULL;

  // Find the node at the requested index
  for (int i = 0; i < index && current != NULL; i++) {
    prev = current;
    current = current->next;
  }

  // Index is outside the list
  if (current == NULL) {
    return NULL;
  }

  // Save the block before removing the node
  block_t *value = current->blk;

  prev->next = current->next;

  free(current);

  return value;
}

bool compareBlks(block_t* a, block_t *b) {

  if (a == NULL || b == NULL) {
    return false;
  }

  return (a->pid == b->pid && a->start == b->start && a->end == b->end);
}

bool compareSize(int a, block_t *b) {  // greater or equal
  
  if(b == NULL) {
    return false;
  }
  
  return a <= (b->end - b->start + 1);
}

bool comparePid(int a, block_t *b) {
  
  if(b == NULL) {
    return false;
  }

  return a == b->pid;
}


bool list_is_in(list_t *l, block_t* value) { 
  node_t *current = l->head;
  while(current != NULL){
    if(compareBlks(value, current->blk)){
      return true;
    }
    current = current->next;
  }
return false; 
}

block_t* list_get_elem_at(list_t *l, int index) { 
 int i;
  block_t* value = NULL;
  if(l->head == NULL){
    return value;
  }
  else if (index == 0){
    return list_get_from_front(l);
  }
  else if (index > 0){
    node_t *current = l->head;
    
    i = 0;
    while(current != NULL){
      if(i == index)
          return(current->blk);
      else {
         current = current->next;
         i++;
      }
    }
  }
  return value; 
}

int list_get_index_of(list_t *l, block_t* value){
 int i = 0;
 node_t *current = l->head;
 if(l->head == NULL){
    return -1;
  }
  
  while (current != NULL){
   if (compareBlks(value,current->blk)){
     return i;
    }
    current = current->next;
    i++;
  }
  return -1; 
}

/* Checks to see if block of Size or greater exists in the list. */
bool list_is_in_by_size(list_t *l, int Size){ 
  node_t *current = l->head;
  while(current != NULL){
    if(compareSize(Size, current->blk)){
      return true;
    }
    current = current->next;
  }
return false; 
}

/* Checks to see if pid of block exists in the list. */
bool list_is_in_by_pid(list_t *l, int pid){ 
  node_t *current = l->head;

  while (current != NULL) {
    if (comparePid(pid, current->blk)) {
      return true;
    }

    current = current->next;
  }

  return false;
}

/* Returns the index at which the given block of Size or greater appears. */
int list_get_index_of_by_Size(list_t *l, int Size){
 int i = 0;
 node_t *current = l->head;
 if(l->head == NULL){
    return -1;
  }
  
  while (current != NULL){
   if (compareSize(Size,current->blk)){
     return i;
    }
    current = current->next;
    i++;
  }

  return -1; 
}
                   
/* Returns the index at which the pid appears. */
int list_get_index_of_by_Pid(list_t *l, int pid){
 int i = 0;
 node_t *current = l->head;
 if(l->head == NULL){
    return -1;
  }
  
  while (current != NULL){
   if (comparePid(pid,current->blk)){
     return i;
    }
    current = current->next;
    i++;
  }

  return -1; 
}