/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define VERBOSE 0

#define NOEDGE 255
#define POSSIBLE_EDGE 128
#define EDGE 0
#define BOOSTBLURFACTOR 90.0
#define ROWS 240
#define COLS 320

#ifndef M_PI
#define M_PI 3.14159265356789202646
#endif

int read_pgm_image(char *infilename, unsigned char image, unsigned int *rows,
    unsigned int *cols);

unsigned int rows = 240;
unsigned int cols = 320;
unsigned char image[ROWS*COLS];     /* The input image */


int main(int argc, char *argv[])
{
   char *infilename = NULL;  /* Name of the input image */
   char *dirfilename = NULL; /* Name of the output gradient direction image */
   char outfilename[128];    /* Name of the output "edge" image */
   char composedfname[128];  /* Name of the output "direction" image */
   // unsigned char *image;     /* The input image */
   unsigned char *edge;      /* The output edge image */
   float sigma,              /* Standard deviation of the gaussian kernel. */
	 tlow,               /* Fraction of the high threshold in hysteresis. */
	 thigh;              /* High hysteresis threshold control. The actual
			        threshold is the (100 * thigh) percentage point
			        in the histogram of the magnitude of the
			        gradient image that passes non-maximal
			        suppression. */
   // infilename = "golfcart.pgm";
   char image_golf[13] = "golfcart.pgm";
   infilename = image_golf;
   /****************************************************************************
   * Get the command line arguments.
   ****************************************************************************/
   // if(argc < 5){
   // fprintf(stderr,"\n<USAGE> %s image sigma tlow thigh [writedirim]\n",argv[0]);
   //    fprintf(stderr,"\n      image:      An image to process. Must be in ");
   //    fprintf(stderr,"PGM format.\n");
   //    fprintf(stderr,"      sigma:      Standard deviation of the gaussian");
   //    fprintf(stderr," blur kernel.\n");
   //    fprintf(stderr,"      tlow:       Fraction (0.0-1.0) of the high ");
   //    fprintf(stderr,"edge strength threshold.\n");
   //    fprintf(stderr,"      thigh:      Fraction (0.0-1.0) of the distribution");
   //    fprintf(stderr," of non-zero edge\n                  strengths for ");
   //    fprintf(stderr,"hysteresis. The fraction is used to compute\n");
   //    fprintf(stderr,"                  the high edge strength threshold.\n");
   //    fprintf(stderr,"      writedirim: Optional argument to output ");
   //    fprintf(stderr,"a floating point");
   //    fprintf(stderr," direction image.\n\n");
   //    exit(1);
   // }

   sigma = 0.6;
   tlow = 0.3;
   thigh = 0.8;
   // infilename = argv[1];
   // sigma = atof(argv[2]);  //atof --> ASCII to float
   // tlow = atof(argv[3]);
   // thigh = atof(argv[4]);

   if(argc == 6) dirfilename = infilename;
   else dirfilename = NULL;

   /****************************************************************************
   * Read in the image. This read function allocates memory for the image.
   ****************************************************************************/
   if(VERBOSE) printf("Reading the image %s.\n", infilename);
   if(read_pgm_image(infilename, image, &rows, &cols) == 0){
      fprintf(stderr, "Error reading the input image, %s.\n", infilename);
      exit(1);
   }

   /****************************************************************************
   * Perform the edge detection. All of the work takes place here.
   ****************************************************************************/
   if(VERBOSE) printf("Starting Canny edge detection.\n");
   if(dirfilename != NULL){
      sprintf(composedfname, "%s_s_%3.2f_l_%3.2f_h_%3.2f.fim", infilename,
      sigma, tlow, thigh);
      dirfilename = composedfname;
   }
   // canny(image, ROWS, COLS, sigma, tlow, thigh, &edge, dirfilename);

   /****************************************************************************
   * Write out the edge image to a file.
   ****************************************************************************/
   sprintf(outfilename, "%s_s_%3.2f_l_%3.2f_h_%3.2f.pgm", infilename,
      sigma, tlow, thigh);
   // if(VERBOSE) printf("Writing the edge iname in the file %s.\n", outfilename);
   // //string constant/string literal is a fixed sequence of characters enclosed in double quotes that cannot be changed during program execution
   // if(write_pgm_image(outfilename, edge, rows, cols, NULL, 255) == 0){        ///"" changed to NULL
   //    fprintf(stderr, "Error writing the edge image, %s.\n", outfilename);
   //    exit(1);
   // }
   return(0); /* exit cleanly */
}
int read_pgm_image(char *infilename, unsigned char image, unsigned int *rows,
    unsigned int *cols)
{
   FILE *fp;
   char buf[71];

   /***************************************************************************
   * Open the input image file for reading if a filename was given. If no
   * filename was provided, set fp to read from standard input.
   ***************************************************************************/
   if(infilename == NULL) fp = stdin;
   else{
      if((fp = fopen(infilename, "r")) == NULL){
         fprintf(stderr, "Error reading the file %s in read_pgm_image().\n",
            infilename);
         return(0);
      }
   }

   /***************************************************************************
   * Verify that the image is in PGM format, read in the number of columns
   * and rows in the image and scan past all of the header information.
   ***************************************************************************/
   fgets(buf, 70, fp);
   if(strncmp(buf,"P5",2) != 0){
      fprintf(stderr, "The file %s is not in PGM format in ", infilename);
      fprintf(stderr, "read_pgm_image().\n");
      if(fp != stdin) fclose(fp);
      return(0);
   }
   do{ fgets(buf, 70, fp); }while(buf[0] == '#');  /* skip all comment lines */
   sscanf(buf, "%u %u", cols, rows);
   do{ fgets(buf, 70, fp); }while(buf[0] == '#');  /* skip all comment lines */

   /***************************************************************************
   * Allocate memory to store the image then read the image from the file.
   ***************************************************************************/
   // if(((*image) = (unsigned char*) malloc((*rows)*(*cols))) == NULL){
   //    fprintf(stderr, "Memory allocation failure in read_pgm_image().\n");
   //    if(fp != stdin) fclose(fp);
   //    return(0);
   // }

   if((*rows) != fread((image), (COLS), (ROWS), fp)){
      fprintf(stderr, "Error reading the image data in read_pgm_image().\n");
      if(fp != stdin) fclose(fp);
      // free((*image));
      return(0);
   }

   if(fp != stdin) fclose(fp);
   return(1);
}

