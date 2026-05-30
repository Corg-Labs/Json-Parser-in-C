/* jsontree.c - A small recursive-descent JSON parser that prints the
 * parsed value as an indented tree. Build: gcc jsontree.c -o jsontree
 * Usage: ./jsontree file.json   (or pipe JSON on stdin) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char *p;
static void value(int depth);

static void skip(void){ while(*p && isspace((unsigned char)*p)) p++; }
static void indent(int d){ for(int i=0;i<d;i++) printf("  "); }

static void string(void){
    putchar('"'); p++;
    while(*p && *p!='"'){ if(*p=='\\'){ putchar(*p++); } putchar(*p++); }
    if(*p=='"') p++;
    putchar('"');
}
static void object(int depth){
    printf("object {\n"); p++;
    skip();
    while(*p && *p!='}'){
        skip(); indent(depth+1);
        if(*p=='"') string();
        printf(": ");
        skip(); if(*p==':') p++; skip();
        value(depth+1);
        printf("\n"); skip();
        if(*p==',') { p++; skip(); }
    }
    if(*p=='}') p++;
    indent(depth); printf("}");
}
static void array(int depth){
    printf("array [\n"); p++;
    skip();
    int i=0;
    while(*p && *p!=']'){
        indent(depth+1); printf("[%d] ", i++);
        value(depth+1);
        printf("\n"); skip();
        if(*p==',') { p++; skip(); }
    }
    if(*p==']') p++;
    indent(depth); printf("]");
}
static void value(int depth){
    skip();
    if(*p=='{') object(depth);
    else if(*p=='[') array(depth);
    else if(*p=='"') string();
    else if(!strncmp(p,"true",4)){ printf("true"); p+=4; }
    else if(!strncmp(p,"false",5)){ printf("false"); p+=5; }
    else if(!strncmp(p,"null",4)){ printf("null"); p+=4; }
    else { /* number */ while(*p && (isdigit((unsigned char)*p)||*p=='-'||*p=='+'||*p=='.'||*p=='e'||*p=='E')) putchar(*p++); }
}
int main(int argc,char**argv){
    char *buf; long n=0,cap=1<<16; buf=malloc(cap);
    FILE *f=(argc>1)?fopen(argv[1],"r"):stdin;
    if(!f){ perror("open"); return 1; }
    int c; while((c=fgetc(f))!=EOF){ if(n>=cap){cap*=2;buf=realloc(buf,cap);} buf[n++]=c; }
    buf[n]=0; if(argc>1) fclose(f);
    p=buf;
    printf("JSON parse tree:\n\n");
    value(0);
    printf("\n");
    free(buf);
    return 0;
}
