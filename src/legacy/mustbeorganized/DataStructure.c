#include <stdlib.h>
#include <limits.h>
#include <mustbeorganized/DataStructure.h>
//==========================================================================================
/*
link: 
 https://www.edureka.co/blog/c-data-structures/#:~:text=Data%20Structures%20in%20C%20are,it%20according%20to%20their%20convenience.
*/
//==========================================================================================
/*
ARRAY

An Array is a sequential collection of elements, of the same data type. They are stored sequentially in memory. An Array is a data structure that holds a similar type of elements. The array elements are not treated as objects in c like they are in java.

Imagine you are at a musical instrument store and I tell you to arrange all the keyboards under the brand Casio at one place one above the other. This sequential collection of records is called an Array. An array is a sequential collection of elements of the same data type. In our example above,  Casio is the data type and all the keyboards you collected are of the brand Casio. All the elements in an array are addressed by a common name.
*/
//==========================================================================================

//A stack is a linear data structure. It follows the last in first out approach. A new item
//is added at the top of a stack. Both insert and deletion operation is performed from one
//end of the stack.
//There are two functions associated with stacks. Push function to add elements to the stack
//and pop function to remove elements from the stack.

Stack* stack_new(unsigned int capacity) {
     Stack* stack = (Stack *)malloc(sizeof(Stack));
     stack->capacity = capacity;
     stack->top = -1;
     stack->array = (int *)malloc((stack->capacity) * sizeof(int));
     return stack;
}
int stack_isFull(Stack *stack) {
     return stack->top == stack->capacity - 1;
}
int stack_isEmpty(Stack *stack) {
     return stack->top == -1;
}
void stack_push(Stack *stack, int item) {
     if (stack_isFull(stack))
     return;
     stack->array[++stack->top] = item;
}
int stack_pop(Stack *stack) {
      if (stack_isEmpty(stack)) {
      	return INT_MIN;
      }
      return stack->array[stack->top--];
}
int stack_peek(Stack *stack) {
      if (stack_isEmpty(stack))
      return INT_MIN;
      return stack->array[stack->top];
}
//==========================================================================================
