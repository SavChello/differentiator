#include "diff.h"

Node* nodeCopy(const Node* node)
{
	nodeAssert(node);
    if (!node) return NULL;

    switch (node->type) 
    {
        case TYPE_OP:    return nodeNewOper(node->data.op, nodeCopy(node->left), nodeCopy(node->right)); 
        case TYPE_CONST: return nodeNewElem(node->data.elem); 
        case TYPE_VAR:   return nodeNewVars(node->data.var_count); 
    }
}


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