/* source: http://marathon.csee.usf.edu/edge/edge_detection.html */
/* URL: ftp://figment.csee.usf.edu/pub/Edge_Comparison/source_code/canny.src */

/* Fall 2026 EECS 222 Assignment 8, step 5: BlurX/BlurY sliced into 4 parallel threads */

/* off-by-one bugs fixed by Rainer Doemer, 10/05/25 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#include "systemc.h"

#define VERBOSE 0

#define NOEDGE 255
#define POSSIBLE_EDGE 128
#define EDGE 0
#define BOOSTBLURFACTOR 90.0
#ifndef M_PI
#define M_PI 3.14159265356789202646
#endif
#define SIGMA 0.6
#define TLOW  0.3
#define THIGH 0.8

#define COLS 2704
#define ROWS 1520
#define SIZE COLS*ROWS
#define VIDEONAME "EngPlaza"
#define IMG_IN    "video/" VIDEONAME "%03d.pgm"
#define IMG_OUT   VIDEONAME "%03d_edges.pgm"
#define IMG_NUM   20 /* number of images processed (1 or more) */
#define AVAIL_IMG 20 /* number of different image frames (1 or more) */
#define SET_STACK_SIZE set_stack_size(128*1024*1024);
/* upper bound for the size of the gaussian kernel
 * SIGMA must be less than 4.0
 * check for 'windowsize' below
 */
#define WINSIZE 21

typedef struct Image_s
{
	unsigned char img[SIZE];

	Image_s(void)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      img[i] = 0;
	   }
	}

	Image_s& operator=(const Image_s& copy)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      img[i] = copy.img[i];
	   }            
	   return *this;
	}

	operator unsigned char*()
	{
	   return img;
	}

	unsigned char& operator[](const int index)
	{
	   return img[index];
	}
} IMAGE;

typedef struct Simage_s
{
	short int simg[SIZE];

	Simage_s(void)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      simg[i] = 0;
	   }
	}

	Simage_s& operator=(const Simage_s& copy)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      simg[i] = copy.simg[i];
	   }            
	   return *this;
	}

	operator short int*()
	{
	   return simg;
	}

	short int& operator[](const int index)
	{
	   return simg[index];
	}
} SIMAGE;

typedef struct Fkernal_s
{
	float fkernal[WINSIZE];

	Fkernal_s(void)
	{
	   for (int i=0; i<WINSIZE; i++)
	   { 
	      fkernal[i] = 0;
	   }
	}

	Fkernal_s& operator=(const Fkernal_s& copy)
	{
	   for (int i=0; i<WINSIZE; i++)
	   { 
	      fkernal[i] = copy.fkernal[i];
	   }            
	   return *this;
	}

	operator float*()
	{
	   return fkernal;
	}

	float& operator[](const int index)
	{
	   return fkernal[index];
	}
} FKERNAL;

typedef struct Fimage_s
{
	float fimg[SIZE];

	Fimage_s(void)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      fimg[i] = 0;
	   }
	}

	Fimage_s& operator=(const Fimage_s& copy)
	{
	   for (int i=0; i<SIZE; i++)
	   { 
	      fimg[i] = copy.fimg[i];
	   }            
	   return *this;
	}

	operator float*()
	{
	   return fimg;
	}

	float& operator[](const int index)
	{
	   return fimg[index];
	}
} FIMAGE;

SC_MODULE(Stimulus){
	IMAGE imageout;
	sc_fifo_out<IMAGE> ImgOut;
	sc_fifo_out<sc_time> tmOut;
	/******************************************************************************
	* Function: read_pgm_image
	* Purpose: This function reads in an image in PGM format. The image can be
	* read in from either a file or from standard input. The image is only read
	* from standard input when infilename = NULL. Because the PGM format includes
	* the number of columns and the number of rows in the image, these are read
	* from the file. Memory to store the image is allocated OUTSIDE this function.
	* The found image size is checked against the expected rows and cols.
	* All comments in the header are discarded in the process of reading the
	* image. Upon failure, this function returns 0, upon sucess it returns 1.
	******************************************************************************/
	int read_pgm_image(const char *infilename, unsigned char *image, int rows, int cols)
	{
	   FILE *fp;
	   char buf[71];
	   int r, c;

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
	   sscanf(buf, "%d %d", &c, &r);
	   if(c != cols || r != rows){
	      fprintf(stderr, "The file %s is not a %d by %d image in ", infilename, cols, rows);
	      fprintf(stderr, "read_pgm_image().\n");
	      if(fp != stdin) fclose(fp);
	      return(0);
	   }
	   do{ fgets(buf, 70, fp); }while(buf[0] == '#');  /* skip all comment lines */

	   /***************************************************************************
	   * Read the image from the file.
	   ***************************************************************************/
	   if((unsigned)rows != fread(image, cols, rows, fp)){
	      fprintf(stderr, "Error reading the image data in read_pgm_image().\n");
	      if(fp != stdin) fclose(fp);
	      return(0);
	   }

	   if(fp != stdin) fclose(fp);
	   return(1);
	}

	void main(void)
	{
	   int i=0, n=0;
	   char infilename[40];

	   for(i=0; i<IMG_NUM; i++)
	   {
	      n = i % AVAIL_IMG;
	      sprintf(infilename, IMG_IN, n+1);
	      /****************************************************************************
	      * Read in the image.
	      ****************************************************************************/
	      if(read_pgm_image(infilename, imageout, ROWS, COLS) == 0){
	         fprintf(stderr, "Error reading the input image, %s.\n", infilename);
	         exit(1);
	      }
	      ImgOut.write(imageout);
		  tmOut.write(sc_time_stamp());
		  printf("%s: Stimulus sent frame %d.\n", sc_time_stamp().to_string().c_str(), i+1);
	   }
	}

	SC_CTOR(Stimulus)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	}
};

SC_MODULE(Monitor){
	IMAGE imagein;
	sc_fifo_in<IMAGE>  ImgIn;
	sc_fifo_in<sc_time> tmIn;
	/******************************************************************************
	* Function: write_pgm_image
	* Purpose: This function writes an image in PGM format. The file is either
	* written to the file specified by outfilename or to standard output if
	* outfilename = NULL. A comment can be written to the header if coment != NULL.
	******************************************************************************/
	int write_pgm_image(const char *outfilename, unsigned char *image, int rows,
	    int cols, const char *comment, int maxval)
	{
	   FILE *fp;

	   /***************************************************************************
	   * Open the output image file for writing if a filename was given. If no
	   * filename was provided, set fp to write to standard output.
	   ***************************************************************************/
	   if(outfilename == NULL) fp = stdout;
	   else{
	      if((fp = fopen(outfilename, "w")) == NULL){
	         fprintf(stderr, "Error writing the file %s in write_pgm_image().\n",
	            outfilename);
	         return(0);
	      }
	   }

	   /***************************************************************************
	   * Write the header information to the PGM file.
	   ***************************************************************************/
	   fprintf(fp, "P5\n%d %d\n", cols, rows);
	   if(comment != NULL)
	      if(strlen(comment) <= 70) fprintf(fp, "# %s\n", comment);
	   fprintf(fp, "%d\n", maxval);

	   /***************************************************************************
	   * Write the image data to the file.
	   ***************************************************************************/
	   if((unsigned)rows != fwrite(image, cols, rows, fp)){
	      fprintf(stderr, "Error writing the image data in write_pgm_image().\n");
	      if(fp != stdout) fclose(fp);
	      return(0);
	   }

	   if(fp != stdout) fclose(fp);
	   return(1);
	}

	void main(void)
	{
	   char outfilename[128];    /* Name of the output "edge" image */
	   int i, n;
		sc_time tm, deltatm, t_recv, t_prev=SC_ZERO_TIME, delta_recv_prev;
        double throughPut = 0.0;
	   for(i=0; i<IMG_NUM; i++)
	   {
	      ImgIn.read(imagein);
		  tm = tmIn.read();
		  t_recv = sc_time_stamp();
		  deltatm = t_recv - tm;
		//   printf("Is my t_prev updating? [1] %s \n", t_prev.to_string().c_str());
          delta_recv_prev = t_recv - t_prev;
          if ( delta_recv_prev != SC_ZERO_TIME) {
			throughPut = 1.0 / delta_recv_prev.to_seconds();
		  }
          t_prev = t_recv;
		//   printf("Is my t_prev updating? [2] %s \n", t_prev.to_string().c_str());
		  printf("%s: Monitor received frame %d with %s delay.\n", sc_time_stamp().to_string().c_str(), i+1, deltatm.to_string().c_str());
        //   41120 ms: 1.820 seconds after previous frame, 0.549 FPS.
          printf("%s: %s after previous frame %d, %lf FPS\n", sc_time_stamp().to_string().c_str(), delta_recv_prev.to_string().c_str(), i, throughPut);
	      /****************************************************************************
	      * Write out the edge image to a file.
	      ****************************************************************************/
	      n = i % AVAIL_IMG;
	      sprintf(outfilename, IMG_OUT, n+1);
	      if(write_pgm_image(outfilename, imagein, ROWS, COLS,"", 255) == 0){
	         fprintf(stderr, "Error writing the edge image, %s.\n", outfilename);
	         exit(1);
	      }

		  
	   }
	   printf("%s: Monitor exits simulation.\n", sc_time_stamp().to_string().c_str());
	      sc_stop();	
	}
	
	SC_CTOR(Monitor)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	}
};

SC_MODULE(DataIn)
{
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_out<IMAGE> ImgOut;
	IMAGE Image;

	void main()
	{
	   while(1)
	   {
	      ImgIn.read(Image);
	      ImgOut.write(Image);
	   }
	}
	
	SC_CTOR(DataIn)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	}
};

SC_MODULE(DataOut)
{
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_out<IMAGE> ImgOut;
	IMAGE Image;

	void main()
	{
	   while(1)
	   {
	      ImgIn.read(Image);
	      ImgOut.write(Image);
	   }
	}
	
	SC_CTOR(DataOut)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	}
};

SC_MODULE(Gaussian_Kernel)
{
	sc_fifo_out<FKERNAL> G_Out;
	sc_fifo_out<int> C_Out;
	FKERNAL gaussian_kernel;
	int kernel_center;
	
	/*******************************************************************************
	* PROCEDURE: make_gaussian_kernel
	* PURPOSE: Create a one dimensional gaussian kernel.
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void make_gaussian_kernel(float sigma, float *kernel, int *windowsize)
	{
	   int i, center;
	   float x, fx, sum=0.0;

	   *windowsize = 1 + 2 * ceil(2.5 * sigma);
	   center = (*windowsize) / 2;


	   for(i=0;i<(*windowsize);i++){
	      x = (float)(i - center);
	      fx = pow(2.71828, -0.5*x*x/(sigma*sigma)) / (sigma * sqrt(6.2831853));
	      kernel[i] = fx;
	      sum += fx;
	   }

	   for(i=0;i<(*windowsize);i++) kernel[i] /= sum;

	}

	// sc_event e_delay;	/* event for timed notify/wait alternative */

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   int windowsize,       /* Dimension of the gaussian kernel. */
	       center;           /* Half of the windowsize. */
	   
	   /****************************************************************************
	   * Create a 1-dimensional gaussian smoothing kernel.
	   ****************************************************************************/
	   while(1)
	   {
	       
	      wait(0, SC_MS);
	      // e_delay.notify(0, SC_MS);	 
	      // wait(e_delay);
	      n_image++;
	      printf("%s: Gaussian_Kernel run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(0, SC_MS).to_string().c_str(), n_image);
	      make_gaussian_kernel(SIGMA, gaussian_kernel, &windowsize);
	      center = windowsize / 2;	   
	      kernel_center = center;
	      G_Out.write(gaussian_kernel);
	      C_Out.write(kernel_center);
	   }
	}
	
	SC_CTOR(Gaussian_Kernel)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	}
};

#define NUM_SLICES 4	/* number of parallel worker threads in BlurX/BlurY */

SC_MODULE(BlurX)
{
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_in<FKERNAL> KernelIn;
	sc_fifo_in<int> CenterIn;
	sc_fifo_out<FIMAGE> TempimOut;
	sc_fifo_out<FKERNAL> KernelOut;	/* pass-through to BlurY */
	sc_fifo_out<int> CenterOut;	/* pass-through to BlurY */

	IMAGE image;
	FKERNAL kernel;
	int center;
	FIMAGE tempim;

	sc_event e_start;			/* main -> workers: input ready */
	sc_event e_done[NUM_SLICES];		/* worker i -> main: slice i done */
	sc_event e_delay[NUM_SLICES];		/* early-wakeup event for timed wait (never notified) */

	/* blur in the x - direction, rows [row_start, row_end) only */
	void blur_x(int row_start, int row_end, int cols)
	{
	   int r, c, cc;         /* Counter variables. */
	   float dot,            /* Dot product summing variable. */
	         sum;            /* Sum of the kernel weights variable. */

	   /****************************************************************************
	   * Blur in the x - direction.
	   ****************************************************************************/
	   for(r=row_start;r<row_end;r++){
	      for(c=0;c<cols;c++){
	         dot = 0.0;
	         sum = 0.0;
	         for(cc=(-center);cc<=center;cc++){
	            if(((c+cc) >= 0) && ((c+cc) < cols)){
	               dot += (float)image[r*cols+(c+cc)] * kernel[center+cc];
	               sum += kernel[center+cc];
	            }
	         }
	         tempim[r*cols+c] = dot/sum;
	      }
	   }
	}

	void worker(int id)
	{
	   while(1)
	   {
	      wait(e_start);
	      /* 1/4 of the back-annotated 1710 ms; wakes early only if e_delay[id] fires */
	      wait(1710.0/NUM_SLICES, SC_MS, e_delay[id]);
	      blur_x((ROWS/NUM_SLICES)*id, (ROWS/NUM_SLICES)*(id+1), COLS);
	      e_done[id].notify(SC_ZERO_TIME);
	   }
	}

	void worker0(void) { worker(0); }
	void worker1(void) { worker(1); }
	void worker2(void) { worker(2); }
	void worker3(void) { worker(3); }

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   while(1)
       	   {
	      ImgIn.read(image);
	      KernelIn.read(kernel);
	      CenterIn.read(center);
	      e_start.notify(SC_ZERO_TIME);
	      wait(e_done[0] & e_done[1] & e_done[2] & e_done[3]);
	      n_image++;
	      printf("%s: BlurX run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(1710.0/NUM_SLICES, SC_MS).to_string().c_str(), n_image);
	      TempimOut.write(tempim);
	      KernelOut.write(kernel);
	      CenterOut.write(center);
	   }
	}

	SC_CTOR(BlurX)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	   SC_THREAD(worker0);
	   SC_THREAD(worker1);
	   SC_THREAD(worker2);
	   SC_THREAD(worker3);
	}
};

SC_MODULE(BlurY)
{
	sc_fifo_in<FKERNAL> KernelIn;
	sc_fifo_in<int> CenterIn;
	sc_fifo_in<FIMAGE> TempimIn;
	sc_fifo_out<SIMAGE> SmoothedimOut;

	FKERNAL kernel;
	int center;
	FIMAGE tempim;
	SIMAGE smoothedim;

	sc_event e_start;			/* main -> workers: input ready */
	sc_event e_done[NUM_SLICES];		/* worker i -> main: slice i done */
	sc_event e_delay[NUM_SLICES];		/* early-wakeup event for timed wait (never notified) */

	/* blur in the y - direction, columns [col_start, col_end) only */
	void blur_y(int col_start, int col_end, int rows, int cols)
	{
	   int r, c, rr;         /* Counter variables. */
	   float dot,            /* Dot product summing variable. */
	         sum;            /* Sum of the kernel weights variable. */

	   /****************************************************************************
	   * Blur in the y - direction.
	   ****************************************************************************/
	   for(c=col_start;c<col_end;c++){
	      for(r=0;r<rows;r++){
	         sum = 0.0;
	         dot = 0.0;
	         for(rr=(-center);rr<=center;rr++){
	            if(((r+rr) >= 0) && ((r+rr) < rows)){
	               dot += tempim[(r+rr)*cols+c] * kernel[center+rr];
	               sum += kernel[center+rr];
	            }
	         }
	         smoothedim[r*cols+c] = (short int)(dot*BOOSTBLURFACTOR/sum + 0.5);
	      }
	   }
	}

	void worker(int id)
	{
	   while(1)
	   {
	      wait(e_start);
	      /* 1/4 of the back-annotated 1820 ms; wakes early only if e_delay[id] fires */
	      wait(1820.0/NUM_SLICES, SC_MS, e_delay[id]);
	      blur_y((COLS/NUM_SLICES)*id, (COLS/NUM_SLICES)*(id+1), ROWS, COLS);
	      e_done[id].notify(SC_ZERO_TIME);
	   }
	}

	void worker0(void) { worker(0); }
	void worker1(void) { worker(1); }
	void worker2(void) { worker(2); }
	void worker3(void) { worker(3); }

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   while(1)
	   {
	      TempimIn.read(tempim);
	      KernelIn.read(kernel);
	      CenterIn.read(center);
	      e_start.notify(SC_ZERO_TIME);
	      wait(e_done[0] & e_done[1] & e_done[2] & e_done[3]);
	      n_image++;
	      printf("%s: BlurY run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(1820.0/NUM_SLICES, SC_MS).to_string().c_str(), n_image);
	      SmoothedimOut.write(smoothedim);
	   }
	}

	SC_CTOR(BlurY)
	{
	   SC_THREAD(main);
	   SET_STACK_SIZE
	   SC_THREAD(worker0);
	   SC_THREAD(worker1);
	   SC_THREAD(worker2);
	   SC_THREAD(worker3);
	}
};

SC_MODULE(Gaussian_Smooth)
{	
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_out<SIMAGE> SmoothedimOut;

	sc_fifo<FKERNAL> knl_q1,knl_q2;
	sc_fifo<FIMAGE> tmp_q;
	sc_fifo<int> int_q1,int_q2;

	Gaussian_Kernel g_kernel;
	BlurX blurx;
	BlurY blury;

	SC_CTOR(Gaussian_Smooth) 
	:knl_q1("knl_q1",1)
	,knl_q2("knl_q2", 1)
	,tmp_q("tmp_q",1)
	,int_q1("int_q1",1)
	,int_q2("int_q2",1)
	,g_kernel("g_kernel")
	,blurx("blurx")
	,blury("blury")
 	{
           /* Gaussian_Kernel -> BlurX */
           g_kernel.C_Out.bind(int_q1);
           g_kernel.G_Out.bind(knl_q1);

           blurx.ImgIn.bind(ImgIn);
           blurx.CenterIn.bind(int_q1);
           blurx.KernelIn.bind(knl_q1);
           blurx.TempimOut.bind(tmp_q);
           blurx.KernelOut.bind(knl_q2);
           blurx.CenterOut.bind(int_q2);


           blury.CenterIn.bind(int_q2);
           blury.KernelIn.bind(knl_q2);
           blury.TempimIn.bind(tmp_q);
           blury.SmoothedimOut.bind(SmoothedimOut);
	}
};

SC_MODULE(Derivative_X_Y)
{
	sc_fifo_in<SIMAGE>	SmoothedimIn;
	sc_fifo_out<SIMAGE> XOut, YOut;
	SIMAGE smoothedim, delta_x, delta_y;
	
	/*******************************************************************************
	* PROCEDURE: derivative_x_y
	* PURPOSE: Compute the first derivative of the image in both the x any y
	* directions. The differential filters that are used are:
	*
	*                                          -1
	*         dx =  -1 0 +1     and       dy =  0
	*                                          +1
	*
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void derivative_x_y(int rows, int cols)
	{
	   int r, c, pos;

	   /****************************************************************************
	   * Compute the x-derivative. Adjust the derivative at the borders to avoid
	   * losing pixels.
	   ****************************************************************************/
	   for(r=0;r<rows;r++){
	      pos = r * cols;
	      delta_x[pos] = smoothedim[pos+1] - smoothedim[pos];
	      pos++;
	      for(c=1;c<(cols-1);c++,pos++){
	         delta_x[pos] = smoothedim[pos+1] - smoothedim[pos-1];
	      }
	      delta_x[pos] = smoothedim[pos] - smoothedim[pos-1];
	   }

	   /****************************************************************************
	   * Compute the y-derivative. Adjust the derivative at the borders to avoid
	   * losing pixels.
	   ****************************************************************************/
	   for(c=0;c<cols;c++){
	      pos = c;
	      delta_y[pos] = smoothedim[pos+cols] - smoothedim[pos];
	      pos += cols;
	      for(r=1;r<(rows-1);r++,pos+=cols){
	         delta_y[pos] = smoothedim[pos+cols] - smoothedim[pos-cols];
	      }
	      delta_y[pos] = smoothedim[pos] - smoothedim[pos-cols];
	   }
	}

	// sc_event e_delay;	/* event for timed notify/wait alternative */

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   while(1)
	   {
	      SmoothedimIn.read(smoothedim);
	       
	      wait(480, SC_MS);
	      // e_delay.notify(480, SC_MS);	 
	      // wait(e_delay);
	      n_image++;
	      printf("%s: Derivative_X_Y run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(480, SC_MS).to_string().c_str(), n_image);
	      derivative_x_y(ROWS, COLS);
	      XOut.write(delta_x);
	      YOut.write(delta_y);
	   }
	}
	
	SC_CTOR(Derivative_X_Y)
	{
           SC_THREAD(main);
           SET_STACK_SIZE
    	}
};


SC_MODULE(Magnitude_X_Y)
{
	sc_fifo_in<SIMAGE> XIn, YIn;
	sc_fifo_out<SIMAGE> XOut, YOut;	/* pass-through to Non_Max_Supp */
	sc_fifo_out<SIMAGE> MagnitudeOut;
	SIMAGE delta_x, delta_y, magnitude;
	
	/*******************************************************************************
	* PROCEDURE: magnitude_x_y
	* PURPOSE: Compute the magnitude of the gradient. This is the square root of
	* the sum of the squared derivative values.
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void magnitude_x_y(int rows, int cols)
	{
	   int r, c, pos, sq1, sq2;

	   for(r=0,pos=0;r<rows;r++){
	      for(c=0;c<cols;c++,pos++){
	         sq1 = (int)delta_x[pos] * (int)delta_x[pos];
	         sq2 = (int)delta_y[pos] * (int)delta_y[pos];
	         magnitude[pos] = (short)(0.5 + sqrt((float)sq1 + (float)sq2));
	      }
	   }
	}

	// sc_event e_delay;	/* event for timed notify/wait alternative */

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   while(1)
	   {
	      XIn.read(delta_x);
	      YIn.read(delta_y);
	       
	      wait(1030, SC_MS);
	      // e_delay.notify(1030, SC_MS);	 
	      // wait(e_delay);
	      n_image++;
	      printf("%s: Magnitude_X_Y run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(1030, SC_MS).to_string().c_str(), n_image);
	      magnitude_x_y(ROWS, COLS);
	      XOut.write(delta_x);
	      YOut.write(delta_y);
	      MagnitudeOut.write(magnitude);
	   }
	}
	
	SC_CTOR(Magnitude_X_Y)
	{
           SC_THREAD(main);
           SET_STACK_SIZE
	}
};


SC_MODULE(Non_Max_Supp)
{
	sc_fifo_in<SIMAGE> GradxIn, GradyIn, MagIn;
	sc_fifo_out<SIMAGE> MagOut;	/* pass-through to Apply_Hysteresis */
	sc_fifo_out<IMAGE> NmsOut;
	SIMAGE gradx, grady, mag;
	IMAGE nms;
	
	/*******************************************************************************
	* PROCEDURE: non_max_supp
	* PURPOSE: This routine applies non-maximal suppression to the magnitude of
	* the gradient image.
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void non_max_supp(int nrows, int ncols, unsigned char *result)
	{
	    int rowcount, colcount,count;
	    short *magrowptr,*magptr;
	    short *gxrowptr,*gxptr;
	    short *gyrowptr,*gyptr,z1,z2;
	    short m00; short gx=0; short gy=0;
	    float mag1, mag2; float xperp=0;float yperp=0;
	    unsigned char *resultrowptr, *resultptr;

	   /****************************************************************************
	   * Zero the edges of the result image.
	   ****************************************************************************/
	    for(count=0,resultrowptr=result,resultptr=result+ncols*(nrows-1);
	        count<ncols; resultptr++,resultrowptr++,count++){
	        *resultrowptr = *resultptr = (unsigned char) 0;
	    }

	    for(count=0,resultptr=result,resultrowptr=result+ncols-1;
	        count<nrows; count++,resultptr+=ncols,resultrowptr+=ncols){
	        *resultptr = *resultrowptr = (unsigned char) 0;
	    }

	   /****************************************************************************
	   * Suppress non-maximum points.
	   ****************************************************************************/
	   for(rowcount=1,magrowptr=mag+ncols+1,gxrowptr=gradx+ncols+1,
	      gyrowptr=grady+ncols+1,resultrowptr=result+ncols+1;
      rowcount<nrows-1; /* bug fix 10/05/25, RD */
	      rowcount++,magrowptr+=ncols,gyrowptr+=ncols,gxrowptr+=ncols,
	      resultrowptr+=ncols){
	      for(colcount=1,magptr=magrowptr,gxptr=gxrowptr,gyptr=gyrowptr,
         resultptr=resultrowptr;colcount<ncols-1; /* bug fix 10/05/25, RD */
	         colcount++,magptr++,gxptr++,gyptr++,resultptr++){
	         m00 = *magptr;
	         if(m00 == 0){
	            *resultptr = (unsigned char) NOEDGE;
	         }
	         else{
	            xperp = -(gx = *gxptr)/((float)m00);
	            yperp = (gy = *gyptr)/((float)m00);
	         }

	         if(gx >= 0){
	            if(gy >= 0){
	                    if (gx >= gy)
	                    {
	                        /* 111 */
	                        /* Left point */
	                        z1 = *(magptr - 1);
	                        z2 = *(magptr - ncols - 1);

	                        mag1 = (m00 - z1)*xperp + (z2 - z1)*yperp;

	                        /* Right point */
	                        z1 = *(magptr + 1);
	                        z2 = *(magptr + ncols + 1);

	                        mag2 = (m00 - z1)*xperp + (z2 - z1)*yperp;
	                    }
	                    else
	                    {
	                        /* 110 */
	                        /* Left point */
	                        z1 = *(magptr - ncols);
	                        z2 = *(magptr - ncols - 1);

	                        mag1 = (z1 - z2)*xperp + (z1 - m00)*yperp;

	                        /* Right point */
	                        z1 = *(magptr + ncols);
	                        z2 = *(magptr + ncols + 1);

	                        mag2 = (z1 - z2)*xperp + (z1 - m00)*yperp;
	                    }
	                }
	                else
	                {
	                    if (gx >= -gy)
	                    {
	                        /* 101 */
	                        /* Left point */
	                        z1 = *(magptr - 1);
	                        z2 = *(magptr + ncols - 1);

	                        mag1 = (m00 - z1)*xperp + (z1 - z2)*yperp;

	                        /* Right point */
	                        z1 = *(magptr + 1);
	                        z2 = *(magptr - ncols + 1);

	                        mag2 = (m00 - z1)*xperp + (z1 - z2)*yperp;
	                    }
	                    else
	                    {
	                        /* 100 */
	                        /* Left point */
	                        z1 = *(magptr + ncols);
	                        z2 = *(magptr + ncols - 1);

	                        mag1 = (z1 - z2)*xperp + (m00 - z1)*yperp;

	                        /* Right point */
	                        z1 = *(magptr - ncols);
	                        z2 = *(magptr - ncols + 1);

	                        mag2 = (z1 - z2)*xperp  + (m00 - z1)*yperp;
	                    }
	                }
	            }
	            else
	            {
	                if ((gy = *gyptr) >= 0)
	                {
	                    if (-gx >= gy)
	                    {
	                        /* 011 */
	                        /* Left point */
	                        z1 = *(magptr + 1);
	                        z2 = *(magptr - ncols + 1);

	                        mag1 = (z1 - m00)*xperp + (z2 - z1)*yperp;

	                        /* Right point */
	                        z1 = *(magptr - 1);
	                        z2 = *(magptr + ncols - 1);

	                        mag2 = (z1 - m00)*xperp + (z2 - z1)*yperp;
	                    }
	                    else
	                    {
	                        /* 010 */
	                        /* Left point */
	                        z1 = *(magptr - ncols);
	                        z2 = *(magptr - ncols + 1);

	                        mag1 = (z2 - z1)*xperp + (z1 - m00)*yperp;

	                        /* Right point */
	                        z1 = *(magptr + ncols);
	                        z2 = *(magptr + ncols - 1);

	                        mag2 = (z2 - z1)*xperp + (z1 - m00)*yperp;
	                    }
	                }
	                else
	                {
	                    if (-gx > -gy)
	                    {
	                        /* 001 */
	                        /* Left point */
	                        z1 = *(magptr + 1);
	                        z2 = *(magptr + ncols + 1);

	                        mag1 = (z1 - m00)*xperp + (z1 - z2)*yperp;

	                        /* Right point */
	                        z1 = *(magptr - 1);
	                        z2 = *(magptr - ncols - 1);

	                        mag2 = (z1 - m00)*xperp + (z1 - z2)*yperp;
	                    }
	                    else
	                    {
	                        /* 000 */
	                        /* Left point */
	                        z1 = *(magptr + ncols);
	                        z2 = *(magptr + ncols + 1);

	                        mag1 = (z2 - z1)*xperp + (m00 - z1)*yperp;

	                        /* Right point */
	                        z1 = *(magptr - ncols);
	                        z2 = *(magptr - ncols - 1);

	                        mag2 = (z2 - z1)*xperp + (m00 - z1)*yperp;
	                    }
	                }
	            }

	            /* Now determine if the current point is a maximum point */

	            if ((mag1 > 0.0) || (mag2 > 0.0))
	            {
	                *resultptr = (unsigned char) NOEDGE;
	            }
	            else
	            {
	                if (mag2 == 0.0)
	                    *resultptr = (unsigned char) NOEDGE;
	                else
	                    *resultptr = (unsigned char) POSSIBLE_EDGE;
	            }
	        }
	    }
	}

	// sc_event e_delay;	/* event for timed notify/wait alternative */

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   IMAGE result;

	   while(1)
	   {
	      GradxIn.read(gradx);
	      GradyIn.read(grady);
	      MagIn.read(mag);    
	       
	      wait(830, SC_MS);
	      // e_delay.notify(830, SC_MS);	 
	      // wait(e_delay);
	      n_image++;
	      printf("%s: Non_Max_Supp run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(830, SC_MS).to_string().c_str(), n_image);
	      non_max_supp(ROWS, COLS, result);
	      nms = result;
	      MagOut.write(mag);
	      NmsOut.write(nms);
	   }
	}
	
	SC_CTOR(Non_Max_Supp)
	{
           SC_THREAD(main);
           SET_STACK_SIZE
	}
};


SC_MODULE(Apply_Hysteresis)
{
	sc_fifo_in<SIMAGE> MagIn;
	sc_fifo_in<IMAGE> NmsIn;
	sc_fifo_out<IMAGE> ImgOut;
	SIMAGE mag;
	IMAGE nms, EdgeImage;
	
	/*******************************************************************************
	* PROCEDURE: follow_edges
	* PURPOSE: This procedure edges is a recursive routine that traces edgs along
	* all paths whose magnitude values remain above some specifyable lower
	* threshhold.
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void follow_edges(unsigned char *edgemapptr, short *edgemagptr, short lowval,
	   int cols)
	{
	   short *tempmagptr;
	   unsigned char *tempmapptr;
	   int i;
	   int x[8] = {1,1,0,-1,-1,-1,0,1},
	       y[8] = {0,1,1,1,0,-1,-1,-1};

	   for(i=0;i<8;i++){
	      tempmapptr = edgemapptr - y[i]*cols + x[i];
	      tempmagptr = edgemagptr - y[i]*cols + x[i];

	      if((*tempmapptr == POSSIBLE_EDGE) && (*tempmagptr > lowval)){
	         *tempmapptr = (unsigned char) EDGE;
	         follow_edges(tempmapptr,tempmagptr, lowval, cols);
	      }
	   }
	}

	/*******************************************************************************
	* PROCEDURE: apply_hysteresis
	* PURPOSE: This routine finds edges that are above some high threshhold or
	* are connected to a high pixel by a path of pixels greater than a low
	* threshold.
	* NAME: Mike Heath
	* DATE: 2/15/96
	*******************************************************************************/
	void apply_hysteresis(int rows, int cols,
		float tlow, float thigh, unsigned char *edge)
	{
	   int r, c, pos, numedges, highcount, lowthreshold, highthreshold, hist[32768];
	   short int maximum_mag=0;

	   /****************************************************************************
	   * Initialize the edge map to possible edges everywhere the non-maximal
	   * suppression suggested there could be an edge except for the border. At
	   * the border we say there can not be an edge because it makes the
	   * follow_edges algorithm more efficient to not worry about tracking an
	   * edge off the side of the image.
	   ****************************************************************************/
	   for(r=0,pos=0;r<rows;r++){
	      for(c=0;c<cols;c++,pos++){
		 if(nms[pos] == POSSIBLE_EDGE) edge[pos] = POSSIBLE_EDGE;
		 else edge[pos] = NOEDGE;
	      }
	   }

	   for(r=0,pos=0;r<rows;r++,pos+=cols){
	      edge[pos] = NOEDGE;
	      edge[pos+cols-1] = NOEDGE;
	   }
	   pos = (rows-1) * cols;
	   for(c=0;c<cols;c++,pos++){
	      edge[c] = NOEDGE;
	      edge[pos] = NOEDGE;
	   }

	   /****************************************************************************
	   * Compute the histogram of the magnitude image. Then use the histogram to
	   * compute hysteresis thresholds.
	   ****************************************************************************/
	   for(r=0;r<32768;r++) hist[r] = 0;
	   for(r=0,pos=0;r<rows;r++){
	      for(c=0;c<cols;c++,pos++){
		 if(edge[pos] == POSSIBLE_EDGE) hist[mag[pos]]++;
	      }
	   }

	   /****************************************************************************
	   * Compute the number of pixels that passed the nonmaximal suppression.
	   ****************************************************************************/
	   for(r=1,numedges=0;r<32768;r++){
	      if(hist[r] != 0) maximum_mag = r;
	      numedges += hist[r];
	   }

	   highcount = (int)(numedges * thigh + 0.5);

	   /****************************************************************************
	   * Compute the high threshold value as the (100 * thigh) percentage point
	   * in the magnitude of the gradient histogram of all the pixels that passes
	   * non-maximal suppression. Then calculate the low threshold as a fraction
	   * of the computed high threshold value. John Canny said in his paper
	   * "A Computational Approach to Edge Detection" that "The ratio of the
	   * high to low threshold in the implementation is in the range two or three
	   * to one." That means that in terms of this implementation, we should
	   * choose tlow ~= 0.5 or 0.33333.
	   ****************************************************************************/
	   r = 1;
	   numedges = hist[1];
	   while((r<(maximum_mag-1)) && (numedges < highcount)){
	      r++;
	      numedges += hist[r];
	   }
	   highthreshold = r;
	   lowthreshold = (int)(highthreshold * tlow + 0.5);


	   /****************************************************************************
	   * This loop looks for pixels above the highthreshold to locate edges and
	   * then calls follow_edges to continue the edge.
	   ****************************************************************************/
	   for(r=0,pos=0;r<rows;r++){
	      for(c=0;c<cols;c++,pos++){
		 if((edge[pos] == POSSIBLE_EDGE) && (mag[pos] >= highthreshold)){
	            edge[pos] = EDGE;
	            follow_edges((edge+pos), (mag+pos), lowthreshold, cols);
		 }
	      }
	   }

	   /****************************************************************************
	   * Set all the remaining possible edges to non-edges.
	   ****************************************************************************/
	   for(r=0,pos=0;r<rows;r++){
	      for(c=0;c<cols;c++,pos++) if(edge[pos] != EDGE) edge[pos] = NOEDGE;
	   }
	}

	// sc_event e_delay;	/* event for timed notify/wait alternative */

	void main(void)
	{
	   int n_image = 0;	/* frame counter for timing log */
	   while(1)
	   {
	      MagIn.read(mag);
	      NmsIn.read(nms);
	       
	      wait(670, SC_MS);
	      // e_delay.notify(670, SC_MS);	 
	      // wait(e_delay);
	      n_image++;
	      printf("%s: Apply_Hysteresis run time %s in the %d edge image.\n", sc_time_stamp().to_string().c_str(), sc_time(670, SC_MS).to_string().c_str(), n_image);
	      apply_hysteresis(ROWS, COLS, TLOW, THIGH, EdgeImage);
	      ImgOut.write(EdgeImage);
	   }
	}
	
	SC_CTOR(Apply_Hysteresis)
	{
           SC_THREAD(main);
           SET_STACK_SIZE
	}
};


SC_MODULE(DUT)
{
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_out<IMAGE> ImgOut;
	sc_fifo<SIMAGE> q1, q2, q3, q4, q5, q6, q7;
	sc_fifo<IMAGE> nms;

	Gaussian_Smooth gaussian_smooth;
	Derivative_X_Y derivative_x_y;
	Magnitude_X_Y magnitude_x_y;
	Non_Max_Supp non_max_supp;
	Apply_Hysteresis apply_hysteresis;
	
	void before_end_of_elaboration(){
		
	}
	
	SC_CTOR(DUT)
	:q1("q1",1)
	,q2("q2",1)
	,q3("q3",1)
	,q4("q4",1)
	,q5("q5",1)
	,q6("q6",1)
	,q7("q7",1)
	,nms("nms",1)
	,gaussian_smooth("gaussian_smooth")
	,derivative_x_y("derivative_x_y")
	,magnitude_x_y("magnitude_x_y")
	,non_max_supp("non_max_supp")
	,apply_hysteresis("apply_hysteresis")
	{
	   gaussian_smooth.ImgIn.bind(ImgIn);
	   gaussian_smooth.SmoothedimOut.bind(q1);
		        
           derivative_x_y.SmoothedimIn.bind(q1);
           derivative_x_y.XOut.bind(q2);
           derivative_x_y.YOut.bind(q3);

           magnitude_x_y.XIn.bind(q2);
           magnitude_x_y.YIn.bind(q3);
           magnitude_x_y.XOut.bind(q4);
           magnitude_x_y.YOut.bind(q5);
           magnitude_x_y.MagnitudeOut.bind(q6);

           non_max_supp.GradxIn.bind(q4);
           non_max_supp.GradyIn.bind(q5);
           non_max_supp.MagIn.bind(q6);
           non_max_supp.MagOut.bind(q7);
           non_max_supp.NmsOut.bind(nms);

           apply_hysteresis.MagIn.bind(q7);
           apply_hysteresis.NmsIn.bind(nms);
           apply_hysteresis.ImgOut.bind(ImgOut);
	}
};

SC_MODULE(Platform)
{
	sc_fifo_in<IMAGE> ImgIn;
	sc_fifo_out<IMAGE> ImgOut;
	sc_fifo<IMAGE> q1;
	sc_fifo<IMAGE> q2;

	DataIn din;
	DUT canny;
	DataOut dout;

	void before_end_of_elaboration(){
	   din.ImgIn.bind(ImgIn);
	   din.ImgOut.bind(q1);
	   canny.ImgIn.bind(q1);
	   canny.ImgOut.bind(q2);
	   dout.ImgIn.bind(q2);
	   dout.ImgOut.bind(ImgOut);
	}

	SC_CTOR(Platform)
	:q1("q1",1)
	,q2("q2",1)
	,din("din")
	,canny("canny")
	,dout("dout")
	{}
};

SC_MODULE(Top)
{
	sc_fifo<IMAGE> q1;
	sc_fifo<IMAGE> q2;
	Stimulus stimulus;
	Platform platform;
	Monitor monitor;
	sc_fifo<sc_time> tm; //time measure queue


	void before_end_of_elaboration(){
	   stimulus.ImgOut.bind(q1);
	   platform.ImgIn.bind(q1);
	   platform.ImgOut.bind(q2);
	   monitor.ImgIn.bind(q2);
	   stimulus.tmOut.bind(tm);
	   monitor.tmIn.bind(tm);
	}

	SC_CTOR(Top)
	:q1("q1",1)
	,q2("q2",1)
	,stimulus("stimulus")
	,platform("platform")
	,monitor("monitor")
	,tm("tm",20)
	{}
};

Top top("top");

int sc_main(int argc, char* argv[])
{
	sc_start();
	return 0;
}
