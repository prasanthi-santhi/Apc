#ifndef HEAD_H
#define HEAD_H

#include<stdio.h>
#include <string.h>
#include <ctype.h>
#include<stdlib.h>


#define SUC 1
#define FAI 0

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;

}Dlist;


/*function declaration*/
int digit_to_list(const char *str,Dlist **head,Dlist **tail);
int insert_at_end(Dlist **head,Dlist **tail,int data);
int insert_at_first(Dlist **head,Dlist **tail,int data);
void print_list(Dlist *head);
int compare_lists(Dlist *head1, Dlist *head2);
int is_zero(Dlist *head);
void remove_leading_zeros(Dlist **head, Dlist **tail);
int sub_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);
int add_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);
//int sub_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);
int mul_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);
int div_lists(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);
#endif
