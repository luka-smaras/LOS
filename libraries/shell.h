#include "IO.h"
#include "string.h"
#include "time.h"

char buffer[128];

void shell_main(){
    while(true){
        input(buffer);
        toupper(buffer);
        if(strcomp(buffer, "TIME")){
            time();
        }
        else if(strcomp(buffer, "DATE")){
            date();
        }
        else if(strcomp(buffer, "NOW")){
            now();
        }
        
        else
        print("Unknown command!");
        putchar('\n');
    }
}