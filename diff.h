#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

typedef double elem_t;

// FIXME: enum mangling
enum Types
{
    OP,
    CONST,
    VAR
};

// FIXME: enum mangling
enum Operations 
{
    ADD,      // сложение
    SUB,      // вычитание
    DIV,      // деление
    MUL,      // умножение
    SQRT,     // корень 
    DEG,      // степень
    DIFF      // дифферинцирование
};

// TODO: naming: Val or val_t, not val
union val 
{
    Operations op;
    elem_t elem;
    int var_count;
};

struct Node
{
    Types type;
    val data;
    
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



#define _ADD(L, R)   nodeNewOper(ADD, L, R)
#define _SUB(L, R)   nodeNewOper(SUB, L, R)
#define _DIV(L, R)   nodeNewOper(DIV, L, R)
#define _MUL(L, R)   nodeNewOper(MUL, L, R)
#define _SQRT(L)     nodeNewOper(SQRT, L, NULL)
#define _DEG(L, R)   nodeNewOper(DEG, L, R)
#define _DIFF(L)     nodeNewOper(DIFF, L, NULL)

#define _NUM(N)      nodeNewElem(N)
#define _VAR(X)      nodeNewVars(X)

#define _DL          diff(node->left)
#define _DR          diff(node->right)
#define _CL          nodeCopy(node->left)
#define _CR          nodeCopy(node->right)


Node*                nodeAlloc      (Types type, Node* left, Node* right);
Node*                nodeNewOper    (Operations data, Node* left, Node* right); 
Node*                nodeNewElem    (elem_t data);
Node*                nodeNewVars    (int data);
const char*          dumpOperations (Operations data);
const char*          dumpVars       (int var_name);
void                 nodeDumpInit   (Node* node, FILE* graph);
void                 nodeDumpLink   (Node* node, FILE* graph);
void                 Dump           (Node* node);
void                 nodeTextReturn (Node* node, const char* filename);
void                 nodePrint      (Node* tree, FILE* file);
int                  checkBuffer    (const char* buffer, Node** node);
Node*                readInOrder    (const char* file_name);
Node*                nodeCopy       (const Node* node);
void                 nodeDestruct   (Node* node);

// FIXME: function definitions in the header??? Move to .cpp
//
Node* nodeAlloc(Types type, Node* left, Node* right)  
{
	// FIXME: assert
    Node *node  = (Node*) calloc(1, sizeof(Node));
	// TODO: maybe assert instead of if(...) {...}
    if (!node) return NULL;

    node->type = type;
    if (left)  left->parent = node;
    if (right) right->parent = node;

    return node;
}

Node* nodeNewOper(Operations data, Node* left, Node* right) 
{
	// FIXME: assert
    Node* node = nodeAlloc(OP, left, right);
    if (!node) return NULL;
    
    node->data.op = data;
    node->left  = left;
    node->right = right;
    return node;
}

Node* nodeNewElem(elem_t data) 
{
    Node* node = nodeAlloc(CONST, NULL, NULL);
    if (!node) return NULL;
    
    node->data.elem = data;
    return node;
}

Node* nodeNewVars(int data) 
{
    Node* node = nodeAlloc(VAR, NULL, NULL);
    if (!node) return NULL;
    
    node->data.var_count = data;
    return node;
}

const char* dumpOperations(Operations data)
{   
    switch (data) 
    {
        case ADD:  return "+";
        case SUB:  return "-";
        case DIV:  return "/";
        case MUL:  return "*";
        case SQRT: return "SQRT";
        case DIFF: return "\'";
        case DEG:  return "^";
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

void nodeDumpInit(Node* node, FILE* graph) 
{   
	// FIXME: assert
    switch (node->type) 
    {
        case OP:    NODE_PRINT(node, "OP",    "%s",  dumpOperations(node->data.op), graph); break;
        case CONST: NODE_PRINT(node, "CONST", "%lg", node->data.elem, graph); break;
        case VAR:   NODE_PRINT(node, "VAR",   "%s",  dumpVars(node->data.var_count), graph); break;
    }

    if (node->left)  nodeDumpInit(node->left, graph);
    if (node->right) nodeDumpInit(node->right, graph);
}

void nodeDumpLink(Node* node, FILE* graph) 
{
	// FIXME: assert
    if (node->left) 
    {
        fprintf(graph, "node%p -> node%p[color=\"#052C05\"];\n", (void*)node, (void*)node->left);
        nodeDumpLink(node->left, graph);
    }
    if (node->right) 
    {
        fprintf(graph, "node%p -> node%p[color=\"#052C05\"];\n", (void*)node, (void*)node->right);
        nodeDumpLink(node->right, graph);
    }
    
    return ;
}

void Dump(Node* node) 
{
	// FIXME: assert
    FILE* graph = fopen("graph.dot", "w");
    fprintf(graph, "digraph G {\n");

    nodeDumpInit(node, graph);
    nodeDumpLink(node, graph);

    fprintf(graph, "}\n");
    fclose(graph);
    system("dot -Tpng graph.dot -o graph_dump.png");
}

void nodeTextReturn(Node* node, const char* filename) 
{
	// FIXME: assert
    FILE* file = fopen(filename, "w"); 
    if (file != NULL) fclose(file);

    file = fopen(filename, "a");
    nodePrint(node, file);
    fclose(file);
}

void nodePrint(Node* node, FILE* file) 
{
	// FIXME: assert
    fprintf(file, "(");

    if (node->left)  nodePrint(node->left,  file);
    switch (node->type) 
    {
        case OP:     fprintf(file, "%s",  dumpOperations(node->data.op));  break;
        case CONST:  fprintf(file, "%lg", node->data.elem);                break;
        case VAR:    fprintf(file, "%s",  dumpVars(node->data.var_count)); break;
    }
    if (node->right) nodePrint(node->right, file);

    fprintf(file, ")");
}

int checkBuffer(const char* buffer, Node** node) 
{
	// FIXME: assert
    if (isdigit(buffer[0])) {
        (*node)->type = CONST;
        (*node)->data.elem = atof(buffer);
    }
    else if (strcmp(buffer, "x") == 0) {
        (*node)->type = VAR;
        (*node)->data.var_count = 1;
    }
    else if (strcmp(buffer, "y") == 0) {
        (*node)->type = VAR;
        (*node)->data.var_count = 2;
    }
    else {
        (*node)->type = OP;
        if (strcmp(buffer, "+") == 0)  (*node)->data.op = ADD;
        if (strcmp(buffer, "-") == 0)  (*node)->data.op = SUB;
        if (strcmp(buffer, "/") == 0)  (*node)->data.op = DIV;
        if (strcmp(buffer, "*") == 0)  (*node)->data.op = MUL;
        if (strcmp(buffer, "SQRT") == 0) (*node)->data.op = SQRT;
        if (strcmp(buffer, "^") == 0)  (*node)->data.op = DEG;
        if (strcmp(buffer, "\'") == 0) (*node)->data.op = DIFF;
    }
    return 1;
}

// TODO: naming: str instead of ptr
Node* createNode(const char** ptr) 
{
    assert(ptr);
    assert(*ptr);

    char buffer[MAX_SIZE] = "";

    if (**ptr == '(') 
    {
        Node* node = (Node*) calloc(1, sizeof(Node)); 
        node->parent = NULL; 
        if (!node) return NULL;

        (*ptr)++;
        node->left  = createNode(ptr);

        buffer[0] = '\0';
        int i = 0;

        while (**ptr != '(' && **ptr != ')')
        {
            buffer[i++] = **ptr;
            (*ptr)++;
        }
        buffer[i] = '\0';

        checkBuffer(buffer, &node);
            
        node->right = createNode(ptr);

        if (node->left)  node->left->parent = node;
        if (node->right) node->right->parent = node;
        if (**ptr == ')') (*ptr)++;

        return node;
    }
    else 
        return NULL;
    
}

Node* readInOrder(const char* file_name) {
	// FIXME: assert
    char* buffer = nullptr; 
    FILE* file = fopen(file_name, "r");

    if (!file) return NULL;

    struct stat file_info;
    fstat(fileno(file), &file_info);

    buffer = (char*) calloc(1, (size_t)(file_info.st_size) + 1); //TODO: прочитать что делает каллок -- потом спрошу
    if (!buffer) return NULL;

    size_t count_chars = fread(buffer, 1, (size_t)(file_info.st_size), file);
    (buffer)[count_chars] = '\0';
    fclose(file);


    const char* ptr = buffer;
    Node* node = createNode(&ptr);
    free(buffer);


    return node;
}


Node* nodeCopy(const Node* node)
{
	// FIXME: assert
    if (!node) return NULL;

    switch (node->type) 
    {
        case OP:    return nodeNewOper(node->data.op, nodeCopy(node->left), nodeCopy(node->right)); 
        case CONST: return nodeNewElem(node->data.elem); 
        case VAR:   return nodeNewVars(node->data.var_count); 
    }
}


Node* diff(const Node* node) 
{
	// FIXME: assert
    switch (node->type) 
    {
        case CONST: return _NUM(0);
        case VAR:   return _NUM(1);
        case OP:
            switch (node->data.op) 
            {
                case ADD:  return _ADD(_DL, _DR);
                case SUB:  return _SUB(_DL, _DR);
                case DIV:  return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), 
                                       _DEG(_CR, _NUM(2)) );
                case MUL:  return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                case SQRT: return _DIV(_NUM(0.5), _SQRT(_CL));
                case DEG:  return _MUL(_CR, _DEG(_CL, _SUB(_CR, _NUM(1))) );
                case DIFF: return _DIFF(_CL);
            }
    }
}


void nodeDestruct(Node* node) {
    if (!node) return ;

    nodeDestruct(node->left);
    nodeDestruct(node->right);

    free(node);
}
