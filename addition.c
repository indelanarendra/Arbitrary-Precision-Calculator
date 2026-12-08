#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	(void)head1;
	(void)head2;
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int carry = 0;

	while (temp1 != NULL || temp2 != NULL || carry != 0)
	{
		int d1 = (temp1 != NULL) ? temp1->data : 0;
		int d2 = (temp2 != NULL) ? temp2->data : 0;

		int sum = d1 + d2 + carry;
		if (insert_at_first(headR, tailR, sum % 10) == FAILURE)
			return FAILURE;

		carry = sum / 10;

		if (temp1 != NULL) 
		temp1 = temp1->prev;
		if (temp2 != NULL) 
		temp2 = temp2->prev;
	}

	remove_leading_zeros(headR, tailR);
	return SUCCESS;
}
