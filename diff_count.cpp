#include "diff.h"




Node* diff(const Node* node) 
{
	nodeAssert(node);
    switch (node->type) 
    {
        case TYPE_CONST: return _NUM(0);
        case TYPE_VAR:   return _NUM(1);
        case TYPE_OP:
            switch (node->data.op) 
            {
                case OP_ADD:  return _ADD(_DL, _DR);
                case OP_SUB:  return _SUB(_DL, _DR);
                case OP_DIV:  return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), 
                                       _DEG(_CR, _NUM(2)) );
                case OP_MUL:  return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                case OP_SQRT: return _DIV(_NUM(0.5), _SQRT(_CR));
                case OP_DEG:  return _MUL(_CR, _DEG(_CL, _SUB(_CR, _NUM(1))) );
                case OP_DIFF: return _DIFF(_CL);
            }
    }
}

bool nodeConvConsts(Node** node)
{
    if (!*node) return false;
    if ((*node)->left)  nodeConvConsts(&(*node)->left);
    if ((*node)->right) nodeConvConsts(&(*node)->right);

    double res = 0;

    if ((*node)->left && (*node)->right && 
        (*node)->left->type == TYPE_CONST && (*node)->right->type == TYPE_CONST)
    {
        switch ((*node)->data.op) 
        {
            case OP_ADD: res = (*node)->left->data.elem + (*node)->right->data.elem;     break;
            case OP_SUB: res = (*node)->left->data.elem - (*node)->right->data.elem;     break;
            case OP_DIV: res = (*node)->left->data.elem / (*node)->right->data.elem;     break;
            case OP_MUL: res = (*node)->left->data.elem * (*node)->right->data.elem;     break;
            case OP_DEG: res = pow((*node)->left->data.elem, (*node)->right->data.elem); break;
        }
        Node* new_node = _NUM(res);
        new_node->parent = (*node)->parent;
        nodeDestruct(*node);
        *node = new_node;
        return true;
    }
    return false;
}

bool nodeConvNeutral(Node** node)
{
    if (!*node) return false;
    if ((*node)->left)  nodeConvConsts(&(*node)->left);
    if ((*node)->right) nodeConvConsts(&(*node)->right);

    if ((*node)->type == TYPE_OP && (*node)->left && (*node)->right) 
    {
        if (
            (((*node)->left->data.var_count == 0) || ((*node)->left->data.var_count == 0))
            &&
            (
            (((*node)->data.op == OP_MUL) && 
            ((*node)->left->data.elem == 1 || (*node)->right->data.elem == 1))
            ||
            ( (*node)->data.op == OP_ADD && 
            ( (((*node)->left->type == TYPE_CONST)  && (*node)->left->data.elem  == 0) || 
              (((*node)->right->type == TYPE_CONST) && (*node)->right->data.elem == 0) ) )
            ||
            ((*node)->data.op == OP_SUB && (*node)->right->data.elem == 0)
            ||
            ((*node)->data.op == OP_DEG && (*node)->left->type == TYPE_VAR
                                        && (*node)->right->data.elem == 1)
            )
        ){
            Node* child = (*node)->left;
            (*node)->left = NULL;
            child->parent = (*node)->parent;
            nodeDestruct(*node);
            *node = child;
            return true;    
        } 

        if ((*node)->data.op == OP_MUL && 
            ((*node)->left->data.elem == 0 || (*node)->right->data.elem == 0))
        {
            Node* new_node = _NUM(0);
            new_node->parent = (*node)->parent;
            nodeDestruct(*node);
            *node = new_node;
            return true;    
        }
        if ((*node)->data.op == OP_DEG && (*node)->type == TYPE_VAR
                                    && (*node)->right->data.elem == 0)
        {
            Node* new_node = _NUM(1);
            new_node->parent = (*node)->parent;
            nodeDestruct(*node);
            *node = new_node;
            return true;    
        }
    }
    return false;
}

int nodeConv(Node** node)
{   
    while (nodeConvConsts(node) || nodeConvNeutral(node)) {};
    return 0;
}


Node* nodeCount(Node* node)
{
    if (!node) return NULL;
    if (node->left)  node->left  = nodeCount(node->left);
    if (node->right) node->right = nodeCount(node->right);

    nodeConv(&node);
    if (node->type == TYPE_OP && node->data.op == OP_DIFF)
    {
        return diff(node->left); 
    }
    return node;
}
