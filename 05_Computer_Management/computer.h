#ifndef COMPUTER_H
#define COMPUTER_H

typedef struct{

    char model[50];
    float frequency;
    int cores;

}processor_t;

typedef struct{

    int capacity; //GB
    int speed;

}memory_t;

typedef struct{

    int id;
    char name[50];
    processor_t cpu;
    memory_t ram;


}computer_t;

computer_t *create_computer(const char *name,const char *model,float frequency,int cores,int capacity,int speed);
void destroy_computer(computer_t *cmp0);
void info(const computer_t *cmp0);
void show_statistics(void);
int update_ram(computer_t *cmp0,int capacity0,int speed);
int update_cpu(computer_t *cmp0,float frequency,int cores);

#endif