#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	(void)tail1;

	if (*head2 == NULL || ((*head2)->data == 0 && (*head2)->next == NULL))
		return FAILURE;

	if (compare_lists(*head1, *head2) < 0)
	{
		return insert_at_last(headR, tailR, 0);
	}

	Dlist *remHead = NULL, *remTail = NULL;
	Dlist *curr = *head1;
	while (curr != NULL)
	{
		if (insert_at_last(&remHead, &remTail, curr->data) == FAILURE)
			return FAILURE;
		remove_leading_zeros(&remHead, &remTail);

		int count = 0;
		while (compare_lists(remHead, *head2) >= 0)
		{
			Dlist *diffHead = NULL, *diffTail = NULL;
			if (subtraction(&remHead, &remTail, head2, tail2, &diffHead, &diffTail) == FAILURE)
				return FAILURE;

			delete_list(&remHead, &remTail);
			remHead = diffHead;
			remTail = diffTail;
			count++;
		}

		if (insert_at_last(headR, tailR, count) == FAILURE)
			return FAILURE;

		curr = curr->next;
	}

	remove_leading_zeros(headR, tailR);
	delete_list(&remHead, &remTail);
	return SUCCESS;
}