#include"apc.h"
static int parse_operand(const char *str, Dlist **head, Dlist **tail, int *sign);
int insert_at_last(Dlist**head,Dlist**tail,int data)
{
    Dlist*new=malloc(sizeof(Dlist));
    if(new==NULL)
    return FAILURE;
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    if(*head==NULL)
    {
        *head=*tail=new;
        return SUCCESS;
    }
    new->prev = *tail;
	(*tail)->next = new;
	*tail = new;
	return SUCCESS;
}
int insert_at_first(Dlist**head,Dlist**tail,int data)
{
    Dlist*new=malloc(sizeof(Dlist));
    if(new==NULL)
    return FAILURE;
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    if(*head==NULL)
    {
        *head=*tail=new;
        return SUCCESS;
    }
    (*head)->prev = new;
    new->next=*head;
    *head=new;
    return SUCCESS;
}
void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    (void)tail;
	while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
	{
		Dlist *temp = *head;
		*head = (*head)->next;
		(*head)->prev = NULL;
		free(temp);
	}
}
int compare_lists(Dlist *head1, Dlist *head2)
{
	int len1 = 0, len2 = 0;
	Dlist *t1 = head1, *t2 = head2;

	while (t1 != NULL) 
    { 
        len1++; 
        t1 = t1->next; 
    }
	while (t2 != NULL) 
    { 
        len2++; 
        t2 = t2->next; 
    }

	if (len1 > len2) 
    return 1;
	if (len1 < len2) 
    return -1;

	while (head1 != NULL && head2 != NULL)
	{
		if (head1->data > head2->data) 
        return 1;
		if (head1->data < head2->data) 
        return -1;
		head1 = head1->next;
		head2 = head2->next;
	}
	return 0;
}
void print_list(Dlist *head, int sign)
{
	if (head == NULL)
	{
		printf("0\n");
		return;
	}
	/* Avoid printing "-0" */
	if (sign == -1 && !(head->data == 0 && head->next == NULL))
		printf("-");

	while (head != NULL)
	{
		printf("%d", head->data);
		head = head->next;
	}
	printf("\n");
}

static int parse_operand(const char *str, Dlist **head, Dlist **tail, int *sign)
{
	int i = 0;
	*sign = 1;

	if (str[i] == '-')
	{
		*sign = -1;
		i++;
	}
	else if (str[i] == '+')
	{
		i++;
	}

	if (str[i] == '\0') /* Only a sign with no digits */
		return FAILURE;

	for (; str[i] != '\0'; i++)
	{
		if (str[i] < '0' || str[i] > '9')
			return FAILURE;
		if (insert_at_last(head, tail, str[i] - '0') == FAILURE)
			return FAILURE;
	}

	remove_leading_zeros(head, tail);
	if ((*head)->data == 0 && (*head)->next == NULL)
		*sign = 1; /* Normalize -0 to +0 */

	return SUCCESS;
}

int digit_to_list(Dlist **head1, Dlist **tail1, int *sign1, Dlist **head2, Dlist **tail2, int *sign2, char *argv[])
{
	if (parse_operand(argv[1], head1, tail1, sign1) == FAILURE)
		return FAILURE;
	if (parse_operand(argv[3], head2, tail2, sign2) == FAILURE)
		return FAILURE;
	return SUCCESS;
}
void delete_list(Dlist**head,Dlist**tail)
{
	Dlist *temp = *head;
	while(temp!=NULL)
	{
		Dlist*next=temp->next;
		free(temp);
		temp=next;
	}
	*head=NULL;
	*tail=NULL;
}