// #include <cstdlib>
// #include <iostream>
// using namespace std;

// // void get_it(char x) { x = 's'; }
// // 
// // void set_it(char *x) { get_it(x); }

// int main()
// {
//     unsigned int rows = 320;
//     unsigned int cols = 240;
//     unsigned char *image;
//     printf("unsigned int: %zu bytes\n", sizeof(unsigned int));
//     printf("unsigned int pointer: %zu bytes\n", sizeof(unsigned int *));
//     printf(" int: %zu bytes\n", sizeof(int));

//     printf("%zu\n", sizeof((unsigned long int)(rows)*(cols)));
//     printf("long unsigned int: %zu bytes\n", sizeof(long unsigned int));
// printf("pointer:      %zu bytes\n", sizeof(void *));


//     unsigned char buf[100];
//     printf("%p %p %p\n", (void*)buf, (void*)&buf[0], (void*)&buf);
//     printf("%p %p\n",    (void*)(buf + 1), (void*)(&buf + 1));

//     char a = 'a';
//     // set_it(&a);
//     printf("%p\n",&a);
//     printf("%d\n", a);

//     char *ab = "aahsdhf";
//      printf("%c\n", *ab);
    
    
//    //  int* image = (int*)malloc(sizeof(int));

//    //  if (image == nullptr) {
//    //      cout << "Memory allocation failed";
//    //      return 0;
//    //  }
//    //  if(((*image) = (unsigned int*) malloc(((*rows)*(*cols))) == 0)){
//    //    return(0);
//    // }

//    //  // *image = 25;

//    //  cout << "Value: " << *image << endl;

//    //  free(image);

//     return 0;
// }


#include <stdio.h>

int main(void) {
    unsigned char buf[3] = {42, 17, 9};

    printf("A: %p\n", (void*)buf);       /* cast applied to buf    */
    printf("B: %p\n", (void*)buf[0]);    /* cast applied to buf[0] */
    printf("C: %d\n", buf[0]);
    printf("D: %d\n", *buf);
    return 0;
}