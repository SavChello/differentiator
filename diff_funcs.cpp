#include "diff.h"

Node* nodeAlloc(Types type, Node* left, Node* right)  
{
	
    Node *node  = (Node*) calloc(1, sizeof(Node));
    nodeAssert(node);

    node->type = type;
    if (left)  left->parent = node;
    if (right) right->parent = node;

    return node;
}

Node* nodeNewOper(Operations data, Node* left, Node* right) 
{
    Node* node = nodeAlloc(TYPE_OP, left, right);
    nodeAssert(node);
    
    node->data.op = data;
    node->left  = left;
    node->right = right;
    return node;
}

Node* nodeNewElem(elem_t data) 
{
    Node* node = nodeAlloc(TYPE_CONST, NULL, NULL);
    nodeAssert(node);
    
    node->data.elem = data;
    return node;
}

Node* nodeNewVars(int data) 
{
    Node* node = nodeAlloc(TYPE_VAR, NULL, NULL);
    nodeAssert(node);

    node->data.var_count = data;
    return node;
}

Node* nodeCopy(const Node* node)
{
	//nodeAssert(node);
    if (!node) return NULL;

    switch (node->type) 
    {
        case TYPE_OP:    return nodeNewOper(node->data.op, nodeCopy(node->left), nodeCopy(node->right)); 
        case TYPE_CONST: return nodeNewElem(node->data.elem); 
        case TYPE_VAR:   return nodeNewVars(node->data.var_count); 
    }
}

const char* dumpOperations(Operations data)
{   
    switch (data) 
    {
        case OP_ADD:  return "+";
        case OP_SUB:  return "-";
        case OP_DIV:  return "/";
        case OP_MUL:  return "*";
        case OP_SQRT: return "SQRT";
        case OP_DIFF: return "\'";
        case OP_DEG:  return "^";
    }
}

const char* dumpVars(int var_name)
{
    switch (var_name)
    {
        case 1: return "x";
        case 2: return "y";
        case 3: return "z";
        default: return "const";
    }
}

void nodeAssert(const Node* node)
{
    assert(node);
    //assert()
}

void nodeDestruct(Node* node) 
{
    if (!node) return ;

    nodeDestruct(node->left);
    nodeDestruct(node->right);

    free(node);
}
