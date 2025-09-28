#include <stdio.h>
#include <stdlib.h>
#include "generic.h"
#include "my_string.h"
#include "generic_vector.h"
#include "avl_tree.h"

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int height(Node* node)
{
    if (node == NULL) return 0;
    return 1 + max(height(node->left), height(node->right));
}



Node* left_rotate(Node* x)
{
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

Node* right_rotate(Node* y)
{
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

Node* left_right_rotate(Node* node)
{
    node->left = left_rotate(node->left);
    return right_rotate(node);
}

Node* right_left_rotate(Node* node)
{
    node->right = right_rotate(node->right);
    return left_rotate(node);
}

TREE avl_tree_init_default(void)
{
    AVL_tree* pMy_tree = (AVL_tree*)malloc(sizeof(AVL_tree));
    if (pMy_tree == NULL) return NULL;
    pMy_tree->root = NULL;
    return pMy_tree;
}

Node* avl_tree_push_recursive(Node* node, MY_STRING key, MY_STRING item);

Status avl_tree_push(TREE hMy_tree, MY_STRING key, MY_STRING item)
{
    AVL_tree* pMy_tree = (AVL_tree*)hMy_tree;
    pMy_tree->root = avl_tree_push_recursive(pMy_tree->root, key, item);
    return SUCCESS;
}

Node* avl_tree_push_recursive(Node* node, MY_STRING key, MY_STRING item)
{
    if (node == NULL)
    {
        node = (Node*)malloc(sizeof(Node));
        if (node == NULL) return NULL;
        node->key = my_string_init_c_string(my_string_c_str(key));
        node->data = generic_vector_init_default(my_string_assignment, my_string_destroy);
        generic_vector_push_back(node->data, item);
        node->left = node->right = NULL;
        return node;
    }

    int cmp = my_string_compare(key, node->key);
    if (cmp < 0)
    {
        node->left = avl_tree_push_recursive(node->left, key, item);
    }
    else if (cmp > 0)
    {
        node->right = avl_tree_push_recursive(node->right, key, item);
    }
    else
    {
        generic_vector_push_back(node->data, item);
    }

    int balance = height(node->left) - height(node->right);

    if (balance > 1)
    {
        if (my_string_compare(key, node->left->key) < 0)
        {
            return right_rotate(node);
        }
        else
        {
            return left_right_rotate(node);
        }
    }

    if (balance < -1)
    {
        if (my_string_compare(key, node->right->key) > 0)
        {
            return left_rotate(node);
        }
        else
        {
            return right_left_rotate(node);
        }
    }

    return node;
}

GENERIC_VECTOR avl_tree_find(TREE hMy_tree, MY_STRING key)
{
    if (hMy_tree == NULL) return NULL;

    AVL_tree* tree = (AVL_tree*)hMy_tree;
    Node* current = tree->root;

    while (current != NULL)
    {
        int cmp = my_string_compare(key, current->key);
        if (cmp == 0)
        {
            return current->data;
        }
        else if (cmp < 0)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return NULL;
}

void avl_tree_destroy(TREE* phMy_tree)
{
    AVL_tree* pMy_tree = (AVL_tree*)*phMy_tree;

    if (pMy_tree->root != NULL)
    {
        if (pMy_tree->root->left != NULL)
        {
            avl_tree_destroy_node(pMy_tree->root->left);
        }

        if (pMy_tree->root->right != NULL)
        {
            avl_tree_destroy_node(pMy_tree->root->right);
        }

        my_string_destroy(&(pMy_tree->root->key));
        generic_vector_destroy(&(pMy_tree->root->data));
        free(pMy_tree->root);
    }

    free(pMy_tree);
    *phMy_tree = NULL;
}

void avl_tree_destroy_node(Node* pNode)
{
    if (pNode == NULL) return;

    if (pNode->key != NULL) my_string_destroy(&(pNode->key));
    if (pNode->data != NULL) generic_vector_destroy(&(pNode->data));

    avl_tree_destroy_node(pNode->left);
    avl_tree_destroy_node(pNode->right);

    free(pNode);
}

GENERIC_VECTOR avl_tree_get_largest_family(TREE hMy_tree, int print_val)
{
    AVL_tree* pMy_tree = (AVL_tree*)hMy_tree;
    GENERIC_VECTOR return_vector = NULL;
    GENERIC_VECTOR temp;
    int i;

    temp = find_max_family(pMy_tree->root, print_val);
    return_vector = generic_vector_init_default(my_string_assignment, my_string_destroy);

    for (i = 0; i < generic_vector_get_size(temp); i++)
    {
        generic_vector_push_back(return_vector, generic_vector_at(temp, i));
    }

    return return_vector;
}

GENERIC_VECTOR find_max_family(Node* root, int print_val)
{
    GENERIC_VECTOR* temp = NULL;

    if (root != NULL)
    {
        if (root->left != NULL)
        {
            temp = find_max_family(root->left, print_val);
            if (temp == NULL || generic_vector_get_size(temp) < generic_vector_get_size(root->data))
            {
                temp = root->data;
            }
        }

        if (root->right != NULL)
        {
            temp = find_max_family(root->right, print_val);
            if (temp == NULL || generic_vector_get_size(temp) < generic_vector_get_size(root->data))
            {
                temp = root->data;
            }
        }

        if (temp == NULL || generic_vector_get_size(temp) < generic_vector_get_size(root->data))
        {
            temp = root->data;
        }
    }

    if (print_val)
    {
        my_string_insertion(root->key, stdout);
        printf(" %d\n", generic_vector_get_size(root->data));
    }

    return temp;
}


