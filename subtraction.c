#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	(void)head1;
	(void)head2;
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int borrow = 0;

	while (temp1 != NULL || temp2 != NULL)
	{
		int d1 = (temp1 != NULL) ? temp1->data : 0;
		int d2 = (temp2 != NULL) ? temp2->data : 0;

		int diff = d1 - d2 - borrow;
		if (diff < 0)
		{
			diff += 10;
			borrow = 1;
		}
		else
		{
			borrow = 0;
		}

		if (insert_at_first(headR, tailR, diff) == FAILURE)
			return FAILURE;

		if (temp1 != NULL) 
			temp1 = temp1->prev;
		if (temp2 != NULL) 
			temp2 = temp2->prev;
	}

	remove_leading_zeros(headR, tailR);
	return SUCCESS;
}