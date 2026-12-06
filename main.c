#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include "editor.h"

static void read_line(char* buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}
static void clear_stdin(){

int c;

while((c=getchar ())!= '\n' && c!=EOF){

  }

}
static void print_menu(void){

printf("\n ---- Text Editor Menu ---- \n");
printf("1. Append Line \n");
printf("2. Insert Line\n");
printf("3. Delete Line\n");
printf("4. Print Buffer\n");
printf("5. Undo\n");
printf("0. Exit\n");
printf("Choice: ");

}
  int main(){
    TextBuffer* mybuffer = create_buffer();
    Stack* undo_stack = create_stack();
       int choice=-1;

    while(1){

print_menu();
scanf("%d" , &choice);
clear_stdin();
    
    switch(choice){

         case 1: {
         char line[256];
         printf(" Enter the line: ");
         read_line(line,sizeof(line));
         append_line(mybuffer,line);
            break;
         }
            case 2:{
             int index;
             char line[256];
             printf("Enter the index:");
             scanf("%d",&index);
              clear_stdin();
              if (mybuffer == NULL || index < 0 || index > mybuffer->count_line) {
             printf("Invalid index.\n");
              break;
    }
               printf("Enter the essay:");
               read_line(line, sizeof(line));
               insert_line(mybuffer,index,line, undo_stack);
               break;
            }
         case 3:{

            int index;
            printf("Enter the number of the line to delete:");
            scanf("%d", &index);
            delete_line(mybuffer,index,undo_stack);
            break;
         }
        case 4:{
         printf("\n");
          printf_buffer(mybuffer);
          break;
        }
         
        case 5:{
          undo(mybuffer, undo_stack);
          break;
        }
        case 0:{
          printf("Exiting...\n");
          free_buffer(mybuffer);
          free_stack(undo_stack);
                    return 0;
        }
       default:{
        
         printf("Please,enter a valid number!\n");
         break;  
       }
      
    }
  }
    return 0;
}



  




































