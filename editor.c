#include "editor.h"


TextBuffer* create_buffer(){

   TextBuffer* newText = (TextBuffer*)malloc(sizeof(TextBuffer));

      newText->head=NULL;
      newText->tail=NULL;
      newText->count_line=0;


        return newText;

}
void append_line(TextBuffer* buffer, const char* text){

Node* newNode = (Node*)malloc(sizeof(Node));
strcpy(newNode->line,text);

if(buffer->head==NULL){
   
   buffer->head=newNode;
   buffer->tail=newNode;
buffer->count_line++;
   newNode->prev=NULL;
   newNode->next=NULL;

   
}
else{

buffer->tail->next=newNode;

newNode->prev=buffer->tail;

buffer->tail=newNode;

buffer->count_line++;
}
}

void printf_buffer(TextBuffer* buffer){

   Node* current= buffer->head;

   while(current!=NULL){
           
     printf("%s\n",current->line);
       current=current->next;

   }
}
Stack*  create_stack(){

   Stack* newStack=(Stack*)malloc(sizeof(Stack));


   if(newStack!=NULL){


      newStack->top=NULL;     
   }
      return newStack;


}
void push( Stack* stack , ActionType type, int row_number, const char* text){


StackNode* new_stack_Node=(StackNode*)malloc(sizeof(StackNode));


     if(new_stack_Node!=NULL){

          new_stack_Node->type=type;
          new_stack_Node->row_number=row_number;
          strcpy(new_stack_Node->text, text);
          new_stack_Node->next=stack->top;
          stack->top=new_stack_Node;
     }
}
StackNode* pop(Stack* stack){

if(stack==NULL || stack->top==NULL){
   return NULL;
}
 
    StackNode* current=stack->top;

    stack->top=stack->top->next;
    return current;
    
  

}
void delete_line(TextBuffer* textbuffer, int row_number, Stack* undo_stack){


  if(textbuffer==NULL || textbuffer->head==NULL || row_number < 0 || row_number >= textbuffer->count_line){
   printf("Invalid index or empty buffer\n");
   return ;
  }
if (row_number == 0) {
    Node* temp = textbuffer->head;
    textbuffer->head = textbuffer->head->next;
    if (textbuffer->head != NULL) {
        textbuffer->head->prev = NULL;
    } else {
        textbuffer->tail = NULL;
    }
    textbuffer->count_line--;
    push(undo_stack, DELETE_LINE, row_number, temp->line);
    free(temp);
    return;
}

int current_row=0;
Node* current=textbuffer->head;
while (current!=NULL && current_row < row_number - 1){


current=current->next;

current_row++;

}
if(current==NULL || current->next==NULL){
   return;
}
Node* temp=current->next;

current->next=temp->next;

if(temp->next!=NULL){

   temp->next->prev=current;
}
else{
   textbuffer->tail=current;
}
textbuffer->count_line--;
push(undo_stack, DELETE_LINE,row_number,temp->line);
free(temp);

}
 void undo(TextBuffer* textbuffer, Stack* undo_stack){

    if(undo_stack==NULL || undo_stack->top==NULL){
      printf("Nothing to undo\n");
      return;
    }
StackNode* last_action=pop(undo_stack);
if(last_action==NULL){
return;
}

if(last_action->type==INSERT_LINE){

   delete_line(textbuffer, last_action->row_number,undo_stack);
}else if(last_action->type==DELETE_LINE){
    insert_line(textbuffer, last_action->row_number,last_action->text, undo_stack);
}
free(last_action);
return;
 }
 void insert_line(TextBuffer* textbuffer, int row_number, const char* text, Stack* undo_stack)
{


if(textbuffer==NULL || row_number < 0 || row_number > textbuffer->count_line){
   printf("Invalid index\n");
   return;
}

Node* newNode=(Node*)malloc(sizeof(Node));

if(newNode==NULL){
   printf("Memory allocation failed");
   
   return;
}

strcpy(newNode->line,text);
 newNode->prev=NULL;
 newNode->next=NULL;

 if(textbuffer->head==NULL){
  textbuffer->head=newNode;
  textbuffer->tail=newNode;
  textbuffer->count_line++;
  push(undo_stack,INSERT_LINE,row_number,text);
  return;
 }
if(row_number==0){

   newNode->next=textbuffer->head;
   textbuffer->head->prev=newNode;
   textbuffer->head=newNode;
   textbuffer->count_line++;
   push(undo_stack,INSERT_LINE,row_number,text);
   return;
}
if(row_number==textbuffer->count_line){
   textbuffer->tail->next=newNode;
   newNode->prev=textbuffer->tail;
   textbuffer->tail=newNode;
   textbuffer->count_line++;
   push(undo_stack,INSERT_LINE,row_number,text);
   return;
}
Node* current=textbuffer->head;
int current_row=0;
while(current->next!=NULL && current_row!=row_number-1){

 current=current->next;

current_row++;

}
newNode->next=current->next;
newNode->prev=current;
current->next->prev=newNode;
current->next=newNode;
textbuffer->count_line++;
push(undo_stack,INSERT_LINE,row_number,text);
return;
}
void free_buffer(TextBuffer* mybuffer){
   if(mybuffer==NULL){
      return;

   }
   Node* current=mybuffer->head;

   while(current!=NULL){

   
    Node* next= current->next;
    free(current);
    current=next;
   }
    free(mybuffer);
}

void free_stack(Stack* stack){

   if(stack==NULL){
      return;
   }
   StackNode* current=stack->top;

   while(current!=NULL){
     
StackNode* next=current->next;
free(current);
current=next;
   }

free(stack);


}






































