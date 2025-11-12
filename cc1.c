#include <stdio.h>
#include <malloc.h>
#include <ctype.h>


#include <stdlib.h>//

typedef struct node
{
    int val;
    struct node *l;
    struct node *r;
}           node;

node  *new_node()
{
    node *tree = calloc(1, sizeof(node));
    tree->l = NULL;
    tree->r = NULL;
    return (tree);
}

int ft_atoi(char c)
{
    int a;
    a = (c - 48);
    return (a);
}


node *prtf(node *root)
{
    int a;
    if (root == NULL)
        return (0);
        
    if (root->r != NULL)
    {
        root->r->val = root->val * root->r->val;
        root = prtf(root->r);
    }
    else if (root->l != NULL)
    {
        if (root->l->r != NULL)
        {
            a = root->val;
            root = prtf(root->l);
            root->val = a + root->val;
        }
        else if (root->l->r == NULL)
        {
           root->l->val = root->val + root->l->val;
           root = prtf(root->l); 
        }
    }
    return (root);
}

int parsin_exp(char *str, int *i)
{
    int t;
    node *root = new_node();
    node *tree = root;
    t = 0;
    while (1)
    {
        if (isdigit(str[*i]) && str[*i + 1] == '+')
        {
            root->val = ft_atoi(str[*i]);
            root->l = new_node();
            root = root->l;
            *i += 2;
        }
        else if (isdigit(str[*i]) && str[*i + 1] == '*')
        {
            root->val = ft_atoi(str[*i]);
            root->r = new_node();
            root = root->r;
            *i += 2;
        }
        else if (str[*i] == '(')
        {
            (*i)++;
            root->val = parsin_exp(str, i);
            if (str[*i] == '+')
            {
                root = root->l;
                root = new_node();
                (*i)++;
            }
            else if (str[*i] == '*')
            {
                root = root->r;
                root = new_node();
                (*i)++;
            }
        }
        else if ((isdigit(str[*i]) && str[*i + 1] == '\0') || str[*i] == '\0')
        {
            if (isdigit(str[*i]) && str[*i + 1] == '\0')
            {
                root->val = ft_atoi(str[*i]);
                (*i)++;
            }
            tree = prtf(tree);
            t = tree->val;
            break ;
        }
        else if ((isdigit(str[*i]) && str[*i + 1] == ')') || str[*i] == ')')
        {
            if (isdigit(str[*i]) && str[*i + 1] == ')')
                root->val = ft_atoi(str[(*i)++]);
            tree = prtf(tree);
            t = tree->val;
            (*i)++;
            break ;
        }
    }
    return (t);
}


int main(int argc, char *av[])
{
    int i;
    int t;

    i = 0;
    t = 0;
    if (argc != 2)
        return (1);
    
    t = parsin_exp(av[1], &i);
    printf("%d\n", t);
    return (0);
    
}