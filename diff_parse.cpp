#include "diff.h"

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