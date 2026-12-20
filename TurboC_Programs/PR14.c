/* Program 14: Double Ended Queue (Deque) - Turbo C compatible */
/*
   Purpose: Menu program for a double ended queue (deque).
   Insertion and deletion are allowed from BOTH left and right ends.
   This version is circular, so free space is reused.
*/
#include<stdio.h>
#include<conio.h>
#include<stdlib.h>

void clear_input();
int deque_full();

#define MAX 5

/* Positions 1 to MAX are used, therefore size is MAX+1. */
int d_queue[MAX + 1];
int rear = 0;
int front = 0;

void r_insert();
void r_delet();
void l_insert();
void l_delet();
void disp();

void main()
{
    int choice, scan_result;
    clrscr();

menu:
    /* Step 1: Show deque operation menu. */
    printf("\n1. Right Insert");
    printf("\n2. Right Delete");
    printf("\n3. Left Insert");
    printf("\n4. Left Delete");
    printf("\n5. Exit");
    printf("\nEnter your choice: ");
    scan_result = scanf("%d", &choice);
    if(scan_result == EOF)
        exit(0);
    if(scan_result != 1)
    {
        /* Letter typed instead of number: clear it and show menu again. */
        printf("\nWrong choice. Please enter a number.");
        clear_input();
        goto menu;
    }

    switch(choice)
    {
        case 1:
            r_insert();
            disp();
            goto menu;
        case 2:
            r_delet();
            disp();
            goto menu;
        case 3:
            l_insert();
            disp();
            goto menu;
        case 4:
            l_delet();
            disp();
            goto menu;
        case 5:
            exit(0);
        default:
            printf("\nWrong choice.");
            goto menu;
    }
}

/* Deque is full when rear is just behind front in the circle. */
int deque_full()
{
    return (front == 1 && rear == MAX) || (front == rear + 1);
}

void r_insert()
{
    int value;

    /* Step 2: Right insertion is possible unless deque is truly full.
       Process: rear moves one step right, wrapping from MAX back
       to 1, so free space on the left side is reused. */
    if(deque_full())
    {
        printf("\nDeque overflow. Deque is full.\n");
        return;
    }

    printf("Enter value to insert at right: ");
    scanf("%d", &value);

    if(front == 0)
    {
        front = 1;
        rear = 1;
    }
    else if(rear == MAX)
        rear = 1;
    else
        rear++;

    d_queue[rear] = value;
}

void l_insert()
{
    int value;

    /* Step 3: Left insertion is possible unless deque is truly full.
       Process: front moves one step left, wrapping from 1 back
       to MAX. First element starts at position 1, so inserting
       from the other side afterwards always works until full. */
    if(deque_full())
    {
        printf("\nDeque overflow. Deque is full.\n");
        return;
    }

    printf("Enter value to insert at left: ");
    scanf("%d", &value);

    if(front == 0)
    {
        front = 1;
        rear = 1;
    }
    else if(front == 1)
        front = MAX;
    else
        front--;

    d_queue[front] = value;
}

void l_delet()
{
    int value;

    /* Step 5: Empty deque cannot delete. */
    if(front == 0)
    {
        printf("\nDeque is empty.\n");
        return;
    }

    value = d_queue[front];
    d_queue[front] = 0;
    printf("\n%d deleted from left.\n", value);

    /* Process: front moves right with wrap-around; deleting the
       last element resets both pointers to empty state. */
    if(front == rear)
    {
        front = 0;
        rear = 0;
    }
    else if(front == MAX)
        front = 1;
    else
        front++;
}

void r_delet()
{
    int value;

    /* Step 6: Delete the element at rear. */
    if(front == 0)
    {
        printf("\nDeque is empty.\n");
        return;
    }

    value = d_queue[rear];
    d_queue[rear] = 0;
    printf("\n%d deleted from right.\n", value);

    /* Process: rear moves left with wrap-around from 1 to MAX. */
    if(front == rear)
    {
        front = 0;
        rear = 0;
    }
    else if(rear == 1)
        rear = MAX;
    else
        rear--;
}

void disp()
{
    int i;

    /* Step 7: Display from front to rear following wrap-around,
       because elements may continue from MAX back to position 1. */
    if(front == 0)
    {
        printf("Deque is empty.\n");
        return;
    }

    printf("Deque contains: ");
    i = front;
    while(1)
    {
        printf("%d ", d_queue[i]);
        if(i == rear)
            break;
        if(i == MAX)
            i = 1;
        else
            i++;
    }
    printf("\n");
}

/* Clear leftover characters (like a typed letter) from input.
   Why: If scanf("%d") fails on a letter, that letter stays in the
   input buffer and the menu would loop forever. Reading till end
   of line removes it so the next choice can be typed normally.
   This getchar loop works in Turbo C also. */
void clear_input()
{
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF)
        ;
}
