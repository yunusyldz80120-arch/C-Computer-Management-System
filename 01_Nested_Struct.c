#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct precessor{

    char model[50];
    char frequency[50];
    int cores;

};
struct memory{

    int capacity; //Gb
    int speed;

};
struct computer{

    char name[50];
    struct precessor cpu;
    struct memory ram;


};

void info(struct computer cmp1)
{

    printf("Computer Information\n");
    printf("------------------------------------------------\n");


    printf("Computer name is      : %s\n",cmp1.name);
    printf("------------------------------------------------\n");

    printf("Computer model CPU    : %s\n",cmp1.cpu.model);
    printf("Computer CPU frequency: %s\n",cmp1.cpu.frequency);
    printf("Computer CPU cores    : %d\n",cmp1.cpu.cores);

    printf("------------------------------------------------\n");
    printf("Computer Ram capacity : %d Gb\n",cmp1.ram.capacity);
    printf("Computer Ram speed    : %d\n",cmp1.ram.speed);


}

int main(){


    //-----------------------------------------
    struct precessor cm1;

    strcpy(cm1.model,"intel");
    strcpy(cm1.frequency,"1 MHz");
    cm1.cores = 8;

    //-----------------------------------------

    struct memory m1;
    m1.capacity = 16;
    m1.speed = 3200;

    //-----------------------------------------

    struct computer cmp1;
    strcpy(cmp1.name,"Excalibur");
    cmp1.cpu = cm1;
    cmp1.ram = m1;

    //-----------------------------------------

    info(cmp1);

    return 0;
}
