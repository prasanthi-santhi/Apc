#include "head.h"
int digit_to_list(const char *str,Dlist **head,Dlist **tail)
{
    int sign = 1;
    int i = 0;

    if (str[i] == '-') {
        sign = -1;
        i++;
    }

    if (str[i] == '\0')
        return FAI;

    while (str[i]) {
        if (!isdigit(str[i]))
            return FAI;
        insert_at_end(head, tail, str[i] - '0');
        i++;
    }

    return sign;
}
int insert_at_end(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAI;
    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*head == NULL)
        *head = new;
    else
        (*tail)->next = new;

    *tail = new;

    return SUC;
}
 int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAI;

    new->data = data;
    new->prev = NULL;       // First node so prev = NULL
    new->next = *head;      // New node's next is old head

    // If list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;   // Old head prev should point to new
        *head = new;           // Update head
    }

    return SUC;
}
void print_list(Dlist *head)
{
   Dlist *temp = head;
    while(temp)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
}
// Addition operation
int add_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR)
{
    int carry = 0;

    while (tail1 != NULL || tail2 != NULL)
    {
        int d1 = 0, d2 = 0;

        if (tail1 != NULL)
        {
            d1 = tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            d2 = tail2->data;
            tail2 = tail2->prev;
        }

        int sum = d1 + d2 + carry;
        carry = sum / 10;
        sum = sum % 10;

        // insert result digit at beginning to maintain correct order
        insert_at_first(headR, tailR, sum);
    }

    if (carry > 0)
{
    insert_at_first(headR, tailR, carry);
}
    return SUC;
}
int sub_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR)
{
    // Clear previous result
    *headR = *tailR = NULL;

    int borrow = 0;

    // temp1 always holds the larger number
    Dlist *t1 = tail1;
    Dlist *t2 = tail2;

    while (t1 != NULL || t2 != NULL)
    {
        int d1 = 0, d2 = 0;

        if (t1 != NULL)
        {
            d1 = t1->data;
            t1 = t1->prev;
        }

        if (t2 != NULL)
        {
            d2 = t2->data;
            t2 = t2->prev;
        }

        d1 = d1 - borrow;

        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        int diff = d1 - d2;

        insert_at_first(headR, tailR, diff);
    }

    // Remove leading zeros
    remove_leading_zeros(headR, tailR);

    return SUC;
}
int mul_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    long long num1 = 0, num2 = 0;
    Dlist *t;

    // Convert first list to number
    t = head1;
    while(t) 
    { 
        num1 = num1*10 + t->data; 
        t = t->next; 
    }

    // Convert second list to number
    t = head2;
    while(t) 
    {
         num2 = num2*10 + t->data; 
         t = t->next; 
        }

    long long prod = num1 * num2;

    // If product back to list
    if(prod == 0)
    {
        insert_at_end(headR, tailR, 0);
        //return SUC;
    }
    else
    {
    int rev[30],i=0;

    while(prod > 0)
    {
        rev[i++] = prod % 10;
        prod /= 10;
    }

    // Insert from last digit to first to keep correct order
    for(int j = i-1; j >= 0; j--)
        insert_at_end(headR, tailR, rev[j]);
}

    return SUC;
}
int div_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    // Check if divisor is zero
    if (is_zero(head2))
    {
        // We want output = 0
        insert_at_end(headR, tailR, 0);
        return SUC;
    }
    // If divisor is 0
    if (head2->data == 0 && head2->next == NULL)
        return FAI;   // divide by zero

    // If dividend < divisor → quotient = 0
    if (compare_lists(head1, head2) < 0)
    {
        insert_at_end(headR, tailR, 0);
        return SUC;
    }

    Dlist *cur = head1;
    Dlist *tempHead = NULL, *tempTail = NULL;
    Dlist *qHead = NULL, *qTail = NULL;

    while (cur != NULL)
    {
        // Bring down next digit
        insert_at_end(&tempHead, &tempTail, cur->data);

        // Remove leading zeros from temp
        remove_leading_zeros(&tempHead, &tempTail);

        int count = 0;

        // Subtract divisor until temp < divisor
        while (compare_lists(tempHead, head2) >= 0)
        {
            sub_lists(tempHead, tempTail, head2, tail2,
                      &tempHead, &tempTail);
            count++;
        }

        // Store quotient digit
        insert_at_end(&qHead, &qTail, count);

        cur = cur->next;
    }

    // Remove leading zeros from quotient
    remove_leading_zeros(&qHead, &qTail);

    *headR = qHead;
    *tailR = qTail;

    return SUC;
}
int is_zero(Dlist *head)
{
    while (head)
    {
        if (head->data != 0)
            return 0;
        head = head->next;
    }
    return 1;
}
int compare_lists(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int len1 = 0, len2 = 0;

    // Count digits in list1
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }

    // Count digits in list2
    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    // If lengths differ, longer number is larger
    if (len1 > len2)
        return 1;
    else if (len1 < len2)
        return -1;

    // Same length → compare digit by digit
    temp1 = head1;
    temp2 = head2;

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
            return 1;
        else if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0; // completely equal
}
void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    // If list is empty, do nothing
    if (*head == NULL)
        return;

    Dlist *temp = *head;

    // Move until a non-zero digit OR last remaining node
    while (temp->next != NULL && temp->data == 0)
    {
        temp = temp->next;
        free(*head);
        *head = temp;
        (*head)->prev = NULL;
    }

    // If entire number was zeros, keep only one zero
    if ((*head)->next == NULL && (*head)->data == 0)
        *tail = *head;
    else
    {
        // Update tail properly
        Dlist *t = *head;
        while (t->next != NULL)
            t = t->next;
        *tail = t;
    }
}