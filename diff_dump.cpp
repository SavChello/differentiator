#include "diff.h"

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