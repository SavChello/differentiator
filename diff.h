#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

typedef double elem_t;


enum PtrTypes
{
    PTR_BRACKETS,
    PTR_ALPHA,
    PTR_DIGIT,
    PTR_ELSE
};

enum Types
{
    TYPE_OP,
    TYPE_CONST,
    TYPE_VAR
};

enum Operations 
{
    OP_ADD,      // сложение
    OP_SUB,      // вычитание
    OP_DIV,      // деление
    OP_MUL,      // умножение
    OP_SQRT,     // корень 
    OP_DEG,      // степень
    OP_DIFF      // дифферинцирование
};

union val_t 
{
    Operations op;
    elem_t elem;
    int var_count;
};

struct Node
{
    Types type;
    val_t data;
    
    Node* left;
    Node* right;
    Node* parent;
};

// Do not declare defines in header
#define MAX_SIZE 256
#define NODE_PRINT(node, data_type, percent, data, graph)                                                   \
    fprintf(                                                                                                \
        graph,                                                                                              \
        "node%p [shape=none, margin=0, label=<\n"                                                           \
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" "                                           \
        "cellpadding=\"4\" bgcolor=\"#99FF99\">\n"                                                        \
        "<tr><td colspan=\"2\"><b>%s</b></td></tr>\n"                                                       \
        "<tr><td colspan=\"2\"><b>" percent "</b></td></tr>\n"                                              \
        "<tr><td colspan=\"2\">%p</td></tr>\n"                                                              \
        "<tr> <td>%p</td> <td>%p</td> </tr>\n</table>\n>];\n",                                              \
        (void*)node, data_type, data, (void*)node,                                                          \
        (void*)node->left, (void*)node->right                                                               \
    )



#define _ADD(L, R)   nodeNewOper(OP_ADD, L, R)
#define _SUB(L, R)   nodeNewOper(OP_SUB, L, R)
#define _DIV(L, R)   nodeNewOper(OP_DIV, L, R)
#define _MUL(L, R)   nodeNewOper(OP_MUL, L, R)
#define _SQRT(R)     nodeNewOper(OP_SQRT, NULL, R)
#define _DEG(L, R)   nodeNewOper(OP_DEG, L, R)
#define _DIFF(L)     nodeNewOper(OP_DIFF, L, NULL)

#define _NUM(N)      nodeNewElem(N)
#define _VAR(X)      nodeNewVars(X)

#define _DL          diff(node->left)
#define _DR          diff(node->right)
#define _CL          nodeCopy(node->left)
#define _CR          nodeCopy(node->right)


Node*                nodeAlloc          (Types type, Node* left, Node* right);
Node*                nodeNewOper        (Operations data, Node* left, Node* right); 
Node*                nodeNewElem        (elem_t data);
Node*                nodeNewVars        (int data);
Node*                diff               (const Node* node);
bool                 nodeConvConsts     (Node** node);
bool                 nodeConvNeutral    (Node** node);
int                  nodeConv           (Node** node);
const char*          dumpOperations     (Operations data);
const char*          dumpVars           (int var_name);
void                 nodeDumpInit       (Node* node, FILE* graph);
void                 nodeDumpLink       (Node* node, FILE* graph);
void                 Dump               (Node* node);
void                 nodeTextReturn     (Node* node, const char* filename);
void                 nodePrint          (Node* node, FILE* file);
int                  checkBufferDigit   (const char* buffer, Node** node);
int                  checkBufferAlpha   (const char* buffer, Node** node);
int                  checkBufferOps     (const char* buffer, Node** node);
void                 checkBuffer        (const char* buffer, Node** node);
PtrTypes             checkPtr           (const char ptr);
Node*                createNodeBrackets (const char** ptr);
Node*                createNodeDigit    (const char** ptr);
bool                 checkUseBrackets   (Operations op);
Node*                createNodeAlpha    (const char** ptr);
Node*                createNode         (const char** ptr);
Node*                readInOrder        (const char* file_name);
Node*                nodeCopy           (const Node* node);
Node*                nodeCount          (Node* node);
void                 nodeAssert         (const Node* node);
void                 nodeDestruct       (Node* node);


