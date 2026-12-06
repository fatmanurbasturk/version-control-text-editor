#ifndef EDITOR_H
#define EDITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>




typedef struct  Node{

       char line[256];
      struct Node* prev;
      struct Node* next;

} Node;

typedef enum {

  INSERT_LINE,

  DELETE_LINE

}ActionType;

typedef struct {

      Node* head;
      Node* tail;
      int count_line;

} TextBuffer;
  
typedef struct StackNode{


 int row_number;
   struct Node* text_data;
   char text[256];
   ActionType type;
    struct StackNode* next;
}StackNode;

typedef struct {

StackNode* top;

}Stack;

TextBuffer* create_buffer();

void undo(TextBuffer* textbuffer, Stack* stack);

Stack*  create_stack();

void push( Stack* stack , ActionType type, int row_number, const char* text);

StackNode* pop(Stack* stack);
void append_line(TextBuffer* buffer, const char* text);

void printf_buffer(TextBuffer* buffer);
void insert_line(TextBuffer* textbuffer, int row_number, const char* text,Stack* undo_stack);
void delete_line(TextBuffer* textbuffer, int row_number,Stack* undo_stack);
void free_buffer(TextBuffer* mybuffer);
void free_stack(Stack* stack);
#endif




































