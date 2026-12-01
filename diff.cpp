#include "diff.h"

// XXX, FIXME: reading from argv without argc checking!!!!!
int main(int argc, char* argv[]) 
{
    //Node* expr = _DIFF(_ADD(_SQRT(_VAR(1)), _DEG(_VAR(1), _NUM(3))));
    
    //("DIV"("ADD"("2")("x"))("SUB"("5")("y")))
    //("DIFF"(("SQRT"("x"))"ADD"(("x")"DEG"("3"))))
    if (argc != 2) {
        printf("No files lol \n");
        return 0;
    }
    Node* expr = readInOrder(argv[1]);
    Dump(expr);
    nodeTextReturn(expr, argv[1]);
    nodeDestruct(expr);

}
