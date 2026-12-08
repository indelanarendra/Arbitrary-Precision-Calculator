#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	(void)head1;
	(void)head2;

	if (insert_at_first(headR, tailR, 0) == FAILURE)
		return FAILURE;

	Dlist *temp2 = *tail2;
	int shift = 0;

	while (temp2 != NULL)
	{
		Dlist *headTemp = NULL, *tailTemp = NULL;
		Dlist *temp1 = *tail1;
		int carry = 0;

		while (temp1 != NULL || carry != 0)
		{
			int d1 = (temp1 != NULL) ? temp1->data : 0;
			int prod = (d1 * temp2->data) + carry;

			if (insert_at_first(&headTemp, &tailTemp, prod % 10) == FAILURE)
				return FAILURE;

			carry = prod / 10;

			if (temp1 != NULL)
				temp1 = temp1->prev;
		}

		for (int i = 0; i < shift; i++)
		{
			if (insert_at_last(&headTemp, &tailTemp, 0) == FAILURE)
				return FAILURE;
		}

		Dlist *headSum = NULL, *tailSum = NULL;
		if (addition(headR, tailR, &headTemp, &tailTemp, &headSum, &tailSum) == FAILURE)
			return FAILURE;
		delete_list(headR, tailR);
		delete_list(&headTemp, &tailTemp);
		*headR = headSum;
		*tailR = tailSum;

		shift++;
		temp2 = temp2->prev;
	}

	remove_leading_zeros(headR, tailR);
	return SUCCESS;
}