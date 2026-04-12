#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Define basic instruction types
typedef enum {
    OP_LOAD,
    OP_STORE,
    OP_ALU,
    OP_OTHER
} OpType;

// Data structure to hold parsed instructions
typedef struct {
    char text[64]; 
    OpType type;  
    int rd;        
    int rs1;      
    int rs2;      
} Instruction;

// Function to print the program
void print_program(Instruction prog[], int size, const char* title) {
    printf("\n--- %s ---\n", title);
    for (int i = 0; i < size; i++) {
        printf("%d: %s\n", i, prog[i].text);
    }
}

// The core Instruction Scheduling Algorithm
void schedule_instructions(Instruction prog[], int size) {
    int stalls_prevented = 0;

    for (int i = 0; i < size - 1; i++) {
        
        if (prog[i].type == OP_LOAD) {
            int load_rd = prog[i].rd;
            
           
            if (prog[i+1].rs1 == load_rd || prog[i+1].rs2 == load_rd) {
                printf("\n[!] Hazard Detected! Instruction '%s' needs x%d immediately.\n", prog[i+1].text, load_rd);
                
              
                for (int j = i + 2; j < size; j++) {
                   
                    if (prog[j].rs1 == load_rd || prog[j].rs2 == load_rd) continue;
                    
                   
                    if (prog[j].rd == prog[i+1].rs1 || prog[j].rd == prog[i+1].rs2) continue;
             
                    if (prog[j].rs1 == prog[i+1].rd || prog[j].rs2 == prog[i+1].rd) continue;
                    
                  
                    printf("[*] Found independent filler: '%s'. Reordering...\n", prog[j].text);
                    
                
                    Instruction temp = prog[j];
                    for (int k = j; k > i + 1; k--) {
                        prog[k] = prog[k-1];
                    }
                    
                    prog[i+1] = temp;
                    stalls_prevented++;
                    
                    break; 
                }
            }
        }
    }
    printf("\nTotal stalls prevented: %d\n", stalls_prevented);
}

int main() {
  
    Instruction my_program[] = {
        // text,                 type,      rd, rs1, rs2
        {"lw   x1, 0(x2)",       OP_LOAD,   1,   2,  -1},  
        {"add  x5, x1, x4",      OP_ALU,    5,   1,   4},  
        {"sub  x8, x6, x7",      OP_ALU,    8,   6,   7},  
        {"sw   x5, 4(x2)",       OP_STORE, -1,   5,   2}, 
        {"jal  x0, 0",           OP_OTHER, -1,  -1,  -1}
    };
    
    int num_insts = sizeof(my_program) / sizeof(my_program[0]);



    schedule_instructions(my_program, num_insts);

    print_program(my_program, num_insts, "Optimized Assembly");

    return 0;
}
