//
// Created by gregorgegic on 12/1/26.
//
#include <stdio.h>
#include <stdlib.h>

typedef struct list{
    int value;
    int count;
    struct list * next;
} list;

void end(list *s) {
    while (s != NULL) {
        list *t = s;
        s = s->next;
        free(t);
    }
}

void gettop3(list*s, list *top3[3]) {

    //top 1
    list *t = s;
    top3[0] = t;
    while (t != NULL) {
        if (top3[0]->count < t->count) {
            top3[0] = t;
        }
        t = t->next;
    }
    //2nd
    t = s;
    top3[1] = NULL;
    while (t != NULL) {
        if (t->value != top3[0]->value && ( top3[1] == NULL || top3[1]->count < t->count)) {
            top3[1] = t;
        }
        t = t->next;
    }
    //3rd
    t = s;
    top3[2] = NULL;
    while (t != NULL) {
        if (t->value != top3[0]->value && t->value != top3[1]->value && (top3[2] == NULL || top3[2]->count < t->count)) {
            top3[2] = t;
        }
        t = t->next;
    }
}


void getbot3(list*s, list *bot3[3]) {

    //top 1
    list *t = s;
    bot3[0] = t;
    while (t != NULL) {
        if (bot3[0]->count > t->count) {
            bot3[0] = t;
        }
        t = t->next;
    }
    //2nd
    t = s;
    bot3[1] = NULL;
    while (t != NULL) {
        if (t->value != bot3[0]->value && ( bot3[1] == NULL || bot3[1]->count > t->count)) {
            bot3[1] = t;
        }
        t = t->next;
    }
    //3rd
    t = s;
    bot3[2] = NULL;
    while (t != NULL) {
        if (t->value != bot3[0]->value && t->value != bot3[1]->value && (bot3[2] == NULL || bot3[2]->count > t->count)) {
            bot3[2] = t;
        }
        t = t->next;
    }
}



list* add(list *s, int num) {
    if (s == NULL) {
        s = malloc(sizeof(list));
        s->value = num;
        s->count = 1;
        s->next = NULL;
        return s;
    }
    list *p = s;
    while (p->next != NULL) {
        if (p->value == num) {
            p->count++;
            return s;
        }
        p = p->next;
    }

    if (p->value == num) {
        p->count++;
        return s;
    }

    list *t = malloc(sizeof(list));
    t->value = num;
    t->count = 1;
    t->next = NULL;
    p->next = t;
    return s;

}


int main() {
    FILE *file;
    char line[5];

    file = fopen("../input1.txt", "r");
    if (file == NULL) {
        return 1;
    }

    list *s = nullptr;//start
    while (fgets(line, 5, file) != NULL) {
        int num = atoi(line);
        s = add(s, num);
    }

    fclose(file);
    list* top3[3];
    gettop3(s, top3);
    printf("%d * %d * %d: %d\n", top3[0]->value, top3[1]->value, top3[2]->value, top3[0]->value * top3[1]->value * top3[2]->value);

    list* bot3[3];
    getbot3(s, bot3);
    printf("%d * %d * %d: %d\n", bot3[0]->value, bot3[1]->value, bot3[2]->value, bot3[0]->value * bot3[1]->value * bot3[2]->value);
    end(s);
}