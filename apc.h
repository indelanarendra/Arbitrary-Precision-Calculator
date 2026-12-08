#ifndef APC_H
#define APC_H


#define SUCCESS 0
#define FAILURE -1
#include<stdio.h>
#include<stdlib.h>
typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;

/* Include the prototypes here */
int insert_at_last(Dlist**head,Dlist**tail,int data);

int insert_at_first(Dlist**head,Dlist**tail,int data);
void remove_leading_zeros(Dlist **head, Dlist **tail);
int compare_lists(Dlist *head1, Dlist *head2);
void print_list(Dlist *head, int sign);
int digit_to_list(Dlist **head1, Dlist **tail1, int *sign1, Dlist **head2, Dlist **tail2, int *sign2, char *argv[]);
void delete_list(Dlist**head,Dlist**tail);
/*store the operands into the list */

/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);


/*Division */
int division(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

#endif
