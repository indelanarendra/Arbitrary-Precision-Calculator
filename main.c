#include "apc.h"

int main(int argc, char *argv[])
{
	if (argc != 4)
	{
		printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
		return FAILURE;
	}

	Dlist *head1 = NULL, *tail1 = NULL;
	Dlist *head2 = NULL, *tail2 = NULL;
	Dlist *headR = NULL, *tailR = NULL;
	int sign1 = 1, sign2 = 1, signR = 1;

	char operator = argv[2][0];

	if (digit_to_list(&head1, &tail1, &sign1, &head2, &tail2, &sign2, argv) == FAILURE)
	{
		printf("Invalid operand format.\n");
		return FAILURE;
	}

	switch (operator)
	{
		case '-':
			/* A - B is equivalent to A + (-B); flip sign2 and fall through to '+' */
			sign2 = -sign2;
			/* fall through */

		case '+':
			if (sign1 == sign2)
			{
				/* (+A) + (+B) or (-A) + (-B) */
				signR = sign1;
				addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
			}
			else
			{
				/* Mixed signs: subtract smaller magnitude from larger magnitude */
				int cmp = compare_lists(head1, head2);
				if (cmp >= 0)
				{
					signR = sign1;
					subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
				}
				else
				{
					signR = sign2;
					subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
				}
			}
			printf("Result: ");
			print_list(headR, signR);
			break;
		case'X':	
		case 'x':
			/* call the function to perform the multiplication operation */
			if (multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR) == SUCCESS)
			{
				signR = sign1 * sign2;
				if (headR->data == 0 && headR->next == NULL)
					signR = 1; /* Normalize -0 to 0 */

				printf("Result: ");
				print_list(headR, signR);
			}
			break;

		case '/':
			/* call the function to perform the division operation */
			if (division(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
			{
				printf("Error: Division by zero is undefined.\n");
			}
			else
			{
				signR = sign1 * sign2;
				if (headR->data == 0 && headR->next == NULL)
					signR = 1;

				printf("Result: ");
				print_list(headR, signR);
			}
			break;

		default:
			printf("Invalid Input:-( Try again...\n");
			break;
	}
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);
	return 0;
}