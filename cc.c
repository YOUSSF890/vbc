#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef struct node
{
    int val;
    struct node *l;
    struct node *r;
} node;

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of file\n");
}

int ft_cal(char c)
{
    if (c == '+' || c == '*')
        return (1);
    return (0);
}

int parsin(char *str)
{
    int i;
    int m;
    int n;
    
    i = 0;
    m = 0;
    n = strlen(str);

    if (!isdigit(str[i]) && str[i] != '(')
        return (unexpected(str[i]), 1);
    while (str[i])
    {
        if (!isdigit(str[i]) && str[i] != '(' && str[i] != ')' && !ft_cal(str[i]))
            return (unexpected(str[i]),printf("1\n"), 1);
        if (i + 1 < n && isdigit(str[i]) && (isdigit(str[i + 1]) || str[i + 1] == '('))
            return (unexpected(str[i + 1]),printf("2\n"), 1);
        if (i + 1 < n && ft_cal(str[i]) && (ft_cal(str[i + 1]) || str[i + 1] == '\0' || str[i + 1] == ')'))
            return (unexpected(str[i + 1]),printf("3\n"), 1);
        if (i + 1 < n && str[i] == ')' && (isdigit(str[i + 1]) || str[i + 1] == '('))
            return (unexpected(str[i + 1]),printf("4\n"), 1);
        if (i + 1 < n && str[i] == '(' && (ft_cal(str[i + 1]) || str[i + 1] == ')'))
            return (unexpected(str[i + 1]),printf("5\n"), 1);
        if (str[i] == '(')
            m++;
        else if (str[i] == ')')
            m--;
        i++;
    }
    if (ft_cal(str[n - 1]))
        return (unexpected(str[n - 1]),printf("5\n"), 1);
    if (m > 0)
        return (unexpected('('), 1);
    else if (m < 0)
        return (unexpected(')'), 1);
}

void    destroy_tree(node *n)
{
    if (!n)
        return ;
    if (n->r != NULL)
        destroy_tree(n->r);
    else if (n->l != NULL)
        destroy_tree(n->l);
    free(n);
}

node *new_node()
{
    node *tree = calloc(1, sizeof(node));
    if (!tree)
        return (NULL);
    tree->l = NULL;
    tree->r = NULL;
    return (tree);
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
        if (root->l->r == NULL)
        {
            root->l->val = root->val + root->l->val;
            root = prtf(root->l);
        }
        else if (root->l->r != NULL)
        {
            a = root->val;
            root = prtf(root->l);
            root->val = a + root->val;
        }
    }
    return (root);
}

int parsin_expr(char *str, int *i)
{
    int t;

    t = 0;
    node *root = new_node();
    node *tree = root;

    while (1)
    {
        if (isdigit(str[*i]) && str[*i + 1] == '+')
        {
            root->val = atoi(&str[*i]);
            root->l = new_node();
            root = root->l;
            *i += 2;
        }
        else if (isdigit(str[*i]) && str[*i + 1] == '*')
        {
            root->val = atoi(&str[*i]);
            root->r = new_node();
            root = root->r;
            *i += 2;
        }
        else if (str[*i] == '(')
        {
            (*i)++;
            root->val = parsin_expr(str, i);
            if (str[*i] == '*')
            {
                root->r = new_node();
                root = root->r;
                (*i)++;
            }
            else if (str[*i] == '+')
            {
                root->l = new_node();
                root = root->l;
                (*i)++;
            }
        }
        else if ((isdigit(str[*i]) && str[*i + 1] == '\0') || str[*i] == '\0')
        {
            if (isdigit(str[*i]) && str[*i + 1] == '\0')
                root->val = atoi(&str[(*i)++]);
            tree = prtf(tree);
            t = tree->val;
            break ;
        }
        else if ((isdigit(str[*i]) && str[*i + 1] == ')') || str[*i] == ')')
        {
            if (isdigit(str[*i]) && str[*i + 1] == ')')
                root->val = atoi(&str[(*i)++]);
            tree = prtf(tree);
            t = tree->val;
            (*i)++;
            break ;
        }
    }
    // destroy_tree(tree);
    return (t);
}

int main(int ac, char *av[])
{
    int i;
    int t;

    i = 0;
    if (ac != 2)
        return (1);
    
    if (parsin(av[1]))
        return (1);

    t = parsin_expr(av[1], &i);
    printf("%d\n", t);
    return (0);
}