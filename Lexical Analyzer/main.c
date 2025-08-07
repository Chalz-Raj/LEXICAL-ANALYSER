#include"head.h"

#define SIZE 1024


char* res_kwords_data [] = { "const","volatile" , "extern","auto", "register","static","signed","unsigned","short","long","double","char","int","float","struct","union","enum","void","typedef",""};
char*res_kwords_non_data[] ={"goto","return","continue","break","if","else","for","while","do","switch","case","deafult","sizeof",""};
char mathsoperators[] = {'/','+','*','-','%','=','>','<','^'};
char bit_wise_operators[]={'&','!','|','~'};
// char *logical_operatorss[] = {"&&","||","==",""};
char symbols[] = {'{','}','(',')','[',']',':',';'};
char *preprocessor_directives[] = { "include", "define", "undef", "ifdef", "ifndef","endif", "if", "else", "elif", "error", "pragma", ""};


char stack[SIZE];
int top = -1;

void push(char ch)
{
    if(top<SIZE -1)
    {
        stack[++top] = ch;
    }
}
char pop()
{
    if(top>=0)
    {
        return stack[top--];
    }
    return '\0';
}
int brackets_matching(char open, char close)
{
    return (open == '(' && close == ')') || (open == '{' && close =='}');
}
int directive_check(char *str){ //include<stdio.h>
    int i = 1;
    char word[1000];
    int j =0;
    while(isalpha(str[i]) && !isspace(str[i]) &&  str[i] != '\n')
    {
        word[j++] = str[i++]; //include
    }
    word[j] = '\0';
    // printf("in function%s\n",word);
    for(int k = 0; preprocessor_directives[k][0] != '\0';k++)
    {
        // printf("word %s\n",word);
        if(strcmp(word,preprocessor_directives[k]) == 0)
        {
            return 1;
        }
    }
    // printf("not a preproccesor directive\n");
    return 0;
}
int res_keyword_check(char *str){
    // printf("str in res is [%s]",str);
    
    int i = 0;
    int j = 0;
    char buffer[1000];
    while(str[i] != '\0')
    {
        buffer[j++] = str[i++];
    }
    buffer[i] = '\0'; 
    for(int j = 0; res_kwords_data[j][0] != '\0';j++)
    {
        if(strcmp(buffer,res_kwords_data[j]) == 0)
        {
            return 1;
        }
    }
    return 0;
}
// int check_for_integer(char *str){
//     // printf("str in int is [%s]",str);
    
//     int i = 0;
//     while(*str)
//     {
//         if(!isdigit(*str))
//         {
//             return 0;
//         }
//         str++;
//     } 
//     return 1;
//     // for(int i = 0;str[i];i++)
//     // {
//     //     if(!isdigit(str[i]))
//     //     {
//     //         return 0;
//     //     }
//     // }
//     // return 1;
// }
int check_for_float(char *str){
    // printf("str in float is [%s]",str);
    int flag = 0;
    while(*str)
    {

        if(*str == '.')
        {
            flag++;
            if(flag > 1)
            {
                return 0;
            }
        }
        else if(!isdigit(*str))
        {
            return 0;
        }
        str++;
    }
    return flag == 1; // not my condition, bcoz 12345 is also a valid integer, in end it would return 1 for that also
}
int check_for_single_characters(char *str){
    // printf("str in singke is [%s]",str);
    // int i =0;
    // if(str[0] == '\'' && str[2] == '\'' && strlen(str)==3)
    // {
    //     return 1;
    // }
    // else{
    //     return 0;
    // }
    return strlen(str) == 3 && str[0] == '\'' && str[2] == '\'';

}
int check_for_strings(char *str){
    // int i = 0;
   
    // if
    // {
    //     return 1;
    // }
    // else
    // {
    //     return 0;
    // }
    // printf("str in singke_str is [%s]",str);
    return str[0] == '"' && str[strlen(str) - 1] == '"';
}

int res_keyword_non_data(char *str){
    // printf("str in res_non is [%s]",str);
    
    int i = 0;
    int j = 0;
    char buffer[1000];
    while(str[i] != '\0')
    {
        buffer[j++] = str[i++];
    }
    buffer[i] = '\0';

    for(int j = 0; res_kwords_non_data[j][0] != '\0';j++)
    {
        // printf("%d in non %s\n",j , buffer);
        
        if(strcmp(buffer,res_kwords_non_data[j]) == 0)
        {
            return 1;
        }
    }
    return 0;
}
int error_for_strings(char *str){

    // if(str[0] == '"' && str[strlen(str) - 1] != '"') 
    // {
    //     return 1;
    // }
    // else
    // {
    //     return 0;
    // }
    return str[0] == '"' && str[strlen(str)-1] != '"';
}
int error_for_single_character(char *str){

    // if(str[0] == '\'' && str[strlen(str) - 1] != '\'')
    // {
    //     return 1;
    // }
    // else
    // {
    //     return 0;
    // }
    return str[0] == '\'' && str[strlen(str)-1] != '\'';
}
int error_for_single_character_without_quotes(char *str){

    // if(str[0] == '\'' && strlen(str)!= 3)
    // {
    //     return 1;
    // }
    // else
    // {
    //     return 0;
    // }
    return str[0] == '\'' && strlen(str) != 3;
}
int error_for_multiple_dots(char *str){
    int flag = 0;
    while(*str)
    {
        if(*str == '.')
        {
            flag++;
        }

        // if(flag>1)
        // {
        //     return 0;
        // }
        str++;
    }
    return flag>1;
}
int hexa_value_check(char *str)
{
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        int i = 2;
        if (str[i] == '\0') 
            return 0;

        while (str[i] != '\0') {
            if (!((str[i] >= '0' && str[i] <= '9') ||
                  (str[i] >= 'a' && str[i] <= 'f') ||
                  (str[i] >= 'A' && str[i] <= 'F'))) {
                    // printf("ERROR : It's not a hexadecimal value->%s\n",str);
                return 0;
            }
            i++;
        }
        return 1;
    }
    return 0;
}
int integer_and_octal_value_check(char *str)
{
    int i = 1;
    if(str[0] == '0' && str[1] != 'b' && strlen(str)>1 && str[1] != 'x')
    {
        while(str[i] != '\0')
        {
            if(!(str[i]>='0' && str[i] <='7'))
            {
                // printf("ERROR : Not an Octal value ->%s\n",str);
                return 0;
                
            }
            i++;
        }
        return 1;
    }
    else
    {
        while(*str)
        {
            if(!isdigit(*str))
            {
                return 0;
            }
            str++;
        } 
    }
    return 2;
}
int binary_value_check(char *str)
{
    int i = 2;
    if(str[0] == '0' && str[1] == 'b')
    {
        while(str[i] != '\0')
        {
            if(!(str[i] == '0' || str[i] == '1'))
            {
                // printf("ERROR : Binary value not given properly %s\n",str);
                return 0;
            }
            i++;
        }
        return 1;
    }
    else
    {
        return 0;
    }
}
int check(char *str){
    if (strlen(str) == 0) return 1;
    // printf("str in fn [%s]",str);
    if(error_for_strings(str))
    {
        printf("ERROR : INVALID STRING->   %s\n",str);
        return 0;
    }
    if(error_for_single_character(str))
    {
        printf("ERROR : INVALID CHARACTER ->  %s\n",str);
        return 0;
    }
    if(strlen(str)>3 && str[0]=='\'' && str[strlen(str) - 1] =='\'')
    {
        printf("ERROR : INAVLID CHARACTER->  %s\n",str);
        return 0;
    }
    // if(error_for_single_character_without_quotes(str))
    // {
    //     printf("ERROR : characterss are not getting closed properly\n");
    //     return;
    // }
    if(error_for_multiple_dots(str))
    {
        printf("ERROR : INAVLID FLOAT VALUE->  %s\n",str);
        return 0;
    }
    if(str[0] =='0' && (str[1] == 'x' || str[1] == 'X'))
    {
        if(hexa_value_check(str) == 0)
        {
            printf("ERROR : INAVLID HEX VALUE ->  %s\n",str);
            return 0;
        }
        else{
            printf("HEXADECIAML VALUE ->  %s\n",str);
            return 1;
        }
    }
    if(str[0] == '0' && str[1] != 'b' && strlen(str)>1 && str[1] != 'x')
    {
        if(integer_and_octal_value_check(str) == 0)
        {
            printf("ERROR : INVALID OCTAL VALUE->  %s\n",str);
            return 0;
        }
        else
        {
            printf("OCTAL VALUE->  %s\n",str);
            return 1;
        }
        
    }
    if(isdigit(str[0]) && str[0] != '0' && str[1] !='.')
    {
        if(integer_and_octal_value_check(str) == 0)
        {
            printf("ERROR : INVALID INTEGER VALUE->  %s\n",str);
            return 0;
        }
        else
        {
            printf("INTEGER VALUE->  %s\n",str);
            return 1;
        }
    }
    if((str[0] == '0' && str[1] == 'b'))
    { 
        if(binary_value_check(str))
        {
            printf("BINARY VALUE->  %s\n",str);
            return 1;
            
        }
        else
        {
            printf("ERROR : INVALID BINARY VALUE->  %s\n",str);
            return 0;
        }
    }
    if(res_keyword_check(str)){
        
        printf("RESERVED KEYWORD->  %s\n",str);
    }
    else if(res_keyword_non_data(str)){
       
        printf("RESERVED KEYWORD NON DATA-> %s\n",str);
    }
    // else if(check_for_integer(str)){
        
    //     printf("%s -> integer constant\n",str);
    // }
    else if(check_for_float(str)){
       
        printf("FLOAT CONSTANT->    %s\n",str);
    }
    else if(check_for_single_characters(str)){
        
        printf("CHARACTER CONSTANT->    %s\n",str);
    }
    else if(check_for_strings(str)){
        
        printf("STRING CONSTANT->   %s\n",str);
    }
    else{
        // printf("str in identi is [%s]",str);
        printf("IDENTIFIERS->   %s\n",str);
    }
    return 1;
}
int check_symbols(char ch){
    // printf("chn is [%c]",ch);
    for(int i =  0; i<sizeof(symbols) ; i++)
    {
        if(ch ==symbols[i])
        {
            return 1;
        }
    }
    return 0;
}
int check_math_operators(char ch){
    for(int i =  0; i<sizeof(mathsoperators) ; i++)
    {
        if(ch ==mathsoperators[i])
        {
            return 1;
        }
    }
    return 0;   
}
int check_bitwise_operators(char ch){
    for(int i =  0; i<sizeof(bit_wise_operators) ; i++)
    {
        if(ch == bit_wise_operators[i])
        {
            return 1;
        }
    }
    return 0;   
}

// int check_logical_operators(char *str)
// {
//     int i = 0;
//     int j = 0;
//     char buffer[1000];
//     while(str[i] != '\0')
//     {
//         buffer[j++] = str[i++];
//     }
//     buffer[i] = '\0';
//     for(int j = 0; logical_operatorss[j][0] != '\0';j++)
//     {
//         if(strcmp(buffer,logical_operatorss[j]) == 0)
//         {
//             return 1;
//         }
//     }
//     return 0;  
// }

int main(int argc, char*argv[]){
    if(argc>1){
        
        if(strstr(argv[1],".c") != NULL && strcmp(strstr(argv[1],"."),".c") == 0){ 
            FILE *fp = fopen(argv[1],"r");
            if(fp == NULL){
                printf(".c was not opened\n");
                return FAILURE;
            }
            char buffer[1000];
            char ch;
            int i = 0;
            int line_number = 1;
            int flag = 0;
            char string[1000];
            while((ch = fgetc(fp)) != EOF)
            {
                int k = 1;
                // if(ch == '\n')
                // {
                //     line_number++;
                // }
                if(ch == '"')
                {
                   
                    string[0] = '"';
                    while((ch = fgetc(fp)) != EOF && ch !='"' && ch!= '\n')
                    {
                        string[k++] = ch; 
                    }
                    if(ch == '"')
                    {
                        string[k++] = ch;
                    }
                    string[k] = '\0';
                    // printf("string is ->%s\n",string);
                    if(check(string) == 0)
                    {
                        return 0;
                        break;
                    }
                    k = 0;
                    continue;
                }

                if(isalnum(ch) || ch == '_' || ch == '\'' || ch == '.')
                {

                    buffer[i++] = ch;
                }
                else
                {
                    if(i>0)
                    {
                        buffer[i] = '\0';
                        if(check(buffer) == 0)
                        {
                            return 0;
                        }
                        i = 0;

                    }
                    if(check_symbols(ch))
                    {
                        // printf("BRACKETS->%c\n",ch);
                        if(ch == '{' || ch == '(' || ch == '[')
                        {
                            push(ch);
                        }
                        else if(ch == '}' || ch == ')' || ch == ']')
                        {
                            char last = pop();
                            if(!brackets_matching(last,ch))
                            {
                                printf("ERROR : MISMATCHED BRACKETS AT THE LINE->   %d \n",line_number);
                            }
                        }
                    }
                    else if(check_math_operators(ch))
                    {
                        printf("MATH OPERATOR-> %c\n",ch);
                    }
                    else if(check_bitwise_operators(ch))
                    {
                        printf("BITWISE OPERATOR->  %c\n",ch);
                    }

                    if(ch == '#')
                    {
                        char directive[1000];
                        int j = 1;
                        directive[0] = '#';
                        while((ch = fgetc(fp)) != '\n' && ch != '\r')
                        {
                            directive[j++] = ch; //include<stdio.h>
                        }
                        directive[j] = '\0';
                        if(directive_check(directive))
                        {
                            printf("PREPROCESOR DIRECTIVE->    %s \n",directive);
                        }
                    }
                }
            }
            if(i>0)
            { 
                buffer[i] = '\0';
                if(check(buffer) ==0)
                {
                    return 0;
                }
            }
            if(top>=0)
            {
                printf("ERROR : Unmatched brackets found\n");
            }
            fclose(fp);
        }

        else
        {
            printf("Not a .c file\n");
            return FAILURE;
        }
    }
}

