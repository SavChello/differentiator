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

void nodeDumpInit(Node* node, FILE* graph) 
{   
	nodeAssert(node);
    switch (node->type) 
    {
        case TYPE_OP:    NODE_PRINT(node, "TYPE_OP",    "%s",  dumpOperations(node->data.op), graph); break;
        case TYPE_CONST: NODE_PRINT(node, "TYPE_CONST", "%lg", node->data.elem, graph); break;
        case TYPE_VAR:   NODE_PRINT(node, "TYPE_VAR",   "%s",  dumpVars(node->data.var_count), graph); break;
    }

    if (node->left)  nodeDumpInit(node->left, graph);
    if (node->right) nodeDumpInit(node->right, graph);
}

void nodeDumpLink(Node* node, FILE* graph) 
{
	nodeAssert(node);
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
	nodeAssert(node);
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
	nodeAssert(node);
    FILE* file = fopen(filename, "w"); 
    if (file != NULL) fclose(file);

    file = fopen(filename, "a");
    nodePrint(node, file);
    fclose(file);
}

void nodePrint(Node* node, FILE* file) 
{
	nodeAssert(node);
    
    switch (node->type)
    {
        case TYPE_CONST:
            fprintf(file, "%lg", node->data.elem);
            break;
        case TYPE_VAR:
            fprintf(file, "%s",  dumpVars(node->data.var_count));
            break;
        case TYPE_OP:
            if (checkUseBrackets(node->data.op)) 
            {
                fprintf(file, "%s(", dumpOperations(node->data.op));
                if (node->right) nodePrint(node->right, file); 
                fprintf(file, ")");
            }
            else 
            {
                fprintf(file, "(");
                if (node->left)  nodePrint(node->left,  file);
                fprintf(file, "%s", dumpOperations(node->data.op));
                if (node->right) nodePrint(node->right, file);
                fprintf(file, ")");
            }
            break;
    }
    
}


int checkBufferDigit(const char* buffer, Node** node)
{
    if (isdigit(buffer[0])) {
        (*node)->type = TYPE_CONST;
        (*node)->data.elem = atof(buffer);
        return 1;
    }
    return 0;
}

int checkBufferAlpha(const char* buffer, Node** node)
{
    if (strcmp(buffer, "x") == 0) {
        (*node)->type = TYPE_VAR;
        (*node)->data.var_count = 1;
        return 1;
    }
    if (strcmp(buffer, "y") == 0) {
        (*node)->type = TYPE_VAR;
        (*node)->data.var_count = 2;
        return 1;
    }
    else if (strcmp(buffer, "SQRT") == 0) {
        (*node)->type = TYPE_OP;
        (*node)->data.op = OP_SQRT;
        return 1;
    }
    return 0;
}
int checkBufferOps(const char* buffer, Node** node)
{
    (*node)->type = TYPE_OP;
    if (strcmp(buffer, "+") == 0)  (*node)->data.op = OP_ADD;
    if (strcmp(buffer, "-") == 0)  (*node)->data.op = OP_SUB;
    if (strcmp(buffer, "/") == 0)  (*node)->data.op = OP_DIV;
    if (strcmp(buffer, "*") == 0)  (*node)->data.op = OP_MUL;
    if (strcmp(buffer, "^") == 0)  (*node)->data.op = OP_DEG;
    if (strcmp(buffer, "\'") == 0) (*node)->data.op = OP_DIFF;
    return 0;
}

void checkBuffer(const char* buffer, Node** node) 
{
	nodeAssert(*node);
    
    if (checkBufferDigit(buffer, node)) return ;
    if (checkBufferAlpha(buffer, node)) return ;
    checkBufferOps(buffer, node);

}

PtrTypes checkPtr(const char ptr)
{
    if (ptr == '(')               return PTR_BRACKETS;
    else if (isdigit(ptr))        return PTR_DIGIT;
    else if (isalpha(ptr))        return PTR_ALPHA;
    else                          return PTR_ELSE;
}

Node* createNodeBrackets(const char** ptr)
{   
    char buffer[MAX_SIZE] = "";
    Node* node = (Node*) calloc(1, sizeof(Node));  
    if (!node) return NULL;
    node->parent = NULL;

    (*ptr)++;
    node->left = createNode(ptr);
    buffer[0] = '\0';
    int i = 0;
    
    while(!isalpha(**ptr) && !isdigit(**ptr) && **ptr != '\0' 
                          && **ptr != '(' && **ptr != ')')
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

Node* createNodeDigit(const char** ptr)
{   
    char buffer[MAX_SIZE] = "";
    Node* node = (Node*) calloc(1, sizeof(Node));  
    if (!node) return NULL;
    node->parent = NULL;


    buffer[0] = '\0';
    int i = 0;
        
    while (isdigit(**ptr))
    {   
        buffer[i++] = **ptr;
        (*ptr)++;
    }
    buffer[i] = '\0';
    checkBufferDigit(buffer, &node);
                

    if (node->left)  node->left->parent = node;
    if (node->right) node->right->parent = node;

    return node;
}

bool checkUseBrackets(Operations op)
{   
    switch (op) 
    {   
        case OP_SQRT: return true;
        default:      return false;
    }
}

Node* createNodeAlpha(const char** ptr)
{   
    char buffer[MAX_SIZE] = "";
    Node* node = (Node*) calloc(1, sizeof(Node));  
    if (!node) return NULL;
    node->parent = NULL;
    

    buffer[0] = '\0';
    int i = 0;
    
    while (isalpha(**ptr))
    {   
        buffer[i++] = **ptr;
        (*ptr)++;
    }
    buffer[i] = '\0';

    checkBufferAlpha(buffer, &node);
    
    if (**ptr == '(' && node->type == TYPE_OP && checkUseBrackets((*node).data.op)) (*ptr)++;
    node->right = createNode(ptr);
    if (**ptr == ')' && node->type == TYPE_OP && checkUseBrackets((*node).data.op)) (*ptr)++;

    if (node->left)  node->left->parent = node;
    if (node->right) node->right->parent = node;

    return node;
}



// TODO: naming: str instead of ptr
Node* createNode(const char** ptr) 
{
    assert(ptr);
    assert(*ptr);

    switch (checkPtr(**ptr))
    {
        case PTR_BRACKETS: return createNodeBrackets(ptr); 
        case PTR_DIGIT:    return createNodeDigit(ptr);
        case PTR_ALPHA:    return createNodeAlpha(ptr);
        case PTR_ELSE:     return NULL;
    }
    
}

// ( ( (SQRT(x))+((x)^(3)) ) ')
// ((SQRT(x)+(x^3))')


Node* readInOrder(const char* file_name) {
    char* buffer = nullptr; 
    FILE* file = fopen(file_name, "r");

    assert(file);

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

    assert(node);
    return node;
}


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
