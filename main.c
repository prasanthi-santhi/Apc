#include "head.h"

int main(int argc,char* argv[])
{
    if(argc < 4)
    {
        printf("Invalid argruments\n");
        return 0;
    }
    for (int i = 0; argv[1][i]; i++)
    {
        if (i == 0 && argv[1][i] == '-') continue;   // allow - sign
        if (!isdigit(argv[1][i]))
        {
            printf("Error in Operand1\n");
            return 0;
        }
    }
    if(strcmp(argv[2],"+") && strcmp(argv[2],"-") && strcmp(argv[2],"x") && strcmp(argv[2],"/") )
    {
        printf("operator error\n");
        return 0;
    }
    for (int i = 0; argv[3][i]; i++)
    {
        if (i == 0 && argv[3][i] == '-') continue;   // allow - sign
        if (!isdigit(argv[3][i]))
        {
            printf("Error in Operand2\n");
            return 0;
        }
    }
    //create list for each number
    Dlist *head1 = NULL, *tail1 = NULL;
	Dlist *head2 = NULL, *tail2 = NULL;
	Dlist *headR = NULL, *tailR = NULL;
    // Insert operand1 into list
    //insert opearnd into lis
int sign1, sign2;
sign1 = digit_to_list(argv[1], &head1, &tail1);
sign2 = digit_to_list(argv[3], &head2, &tail2);

char op = argv[2][0];

int result_sign;
if (op == '+')
{
    if (sign1 == sign2)   // same sign → normal addition
    {
        add_lists(head1, tail1, head2, tail2, &headR, &tailR);
        result_sign = sign1;
    }
    else                 // different signs → subtraction
    {
        int cmp = compare_lists(head1, head2);

        if (cmp == 0)
        {
            insert_at_end(&headR, &tailR, 0);
            result_sign = 1;
        }
        else if (cmp > 0)
        {
            sub_lists(head1, tail1, head2, tail2, &headR, &tailR);
            result_sign = sign1;
        }
        else
        {
            sub_lists(head2, tail2, head1, tail1, &headR, &tailR);
            result_sign = sign2;
        }
    }
    printf("Result of add: ");
}
    //perform operation
  // result_sign = 1;

else if (op == '-')
{
    if (sign1 != sign2)        // a - (-b) → a + b
    {
        add_lists(head1, tail1, head2, tail2, &headR, &tailR);
        result_sign = sign1;
    }
    else                       // same signs → subtraction
    {
        int cmp = compare_lists(head1, head2);

        if (cmp == 0)
        {
            insert_at_end(&headR, &tailR, 0);
            result_sign = 1;
        }
        else if (cmp > 0)
        {
            sub_lists(head1, tail1, head2, tail2, &headR, &tailR);
            result_sign = sign1;
        }
        else
        {
            sub_lists(head2, tail2, head1, tail1, &headR, &tailR);
            result_sign = -sign1;   // sign flips
        }
    }

    printf("Result of sub: ");
}

else if (op == 'x')
{
    mul_lists(head1, tail1, head2, tail2, &headR, &tailR);
    result_sign = sign1 * sign2;

    printf("Result of mul: ");
}

else if (op == '/')
{
    div_lists(head1, tail1, head2, tail2, &headR, &tailR);
    result_sign = sign1 * sign2;

    printf("Result of div: ");
}

// --- PRINT RESULT WITH SIGN ---
if (result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
    printf("-");

print_list(headR);
}
