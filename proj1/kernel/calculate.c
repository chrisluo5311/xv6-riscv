#include "calculate.h"

uint64
sys_calculate(void) {
    int x, y;
    uint64 usr_op_addr, usr_result_addr;
    char kernel_op;
    int kernel_result;
    argint(0,&x);
    argint(1,&y);
    argaddr(2, &usr_op_addr);
    argaddr(3, &usr_result_addr);

    // copy the operator from user space to kernel space
    if (copyin(myproc()->pagetable, &kernel_op, usr_op_addr, sizeof(kernel_op)) < 0)
        return -1;

    switch (kernel_op) {
        case '+': kernel_result = x + y; break;
        case '-': kernel_result = x - y; break;
        case '*': kernel_result = x * y; break;
        case '/':
            if (y == 0) return -1; 
            kernel_result = x / y;
            break;
        default:
            return -1;  
    }

    // copy the result from kernel space to user space
    if (copyout(myproc()->pagetable, usr_result_addr, (char*)&kernel_result, sizeof(kernel_result)) < 0)
        return -1;  

    return 0;
}
