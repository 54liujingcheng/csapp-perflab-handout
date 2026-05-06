/********************************************************
 * Kernels to be optimized for the CS:APP Performance Lab
 ********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "defs.h"
/* 
 * Please fill in the following team struct 
 */
team_t team = {
    "ljc",              /* Team name */

    "Harry Q. Bovik",     /* First member full name */
    "bovik@nowhere.edu",  /* First member email address */

    "ljc",                   /* Second member full name (leave blank if none) */
    "ljc25@mails.tsinghua.edu.cn"                    /* Second member email addr (leave blank if none) */
};

/***************
 * ROTATE KERNEL
 ***************/

/******************************************************
 * Your different versions of the rotate kernel go here
 ******************************************************/
void rotate_my(int dim,pixel *src,pixel *dst){
	const int bsize=16;
	for(int ii=0;ii<(dim/bsize)*bsize;ii+=bsize){
		for(int jj=0;jj<(dim/bsize)*bsize;jj+=bsize){
			for(int j=jj;j<jj+bsize;j++){
				pixel* Dst=dst+(dim-j-1)*dim+ii;
				pixel* Src=src+ii*dim+j;
	                
					*Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
	                *Dst = *Src; Dst++; Src += dim;
			}
		}
	}
}
/* 
 * naive_rotate - The naive baseline version of rotate 
 */
char naive_rotate_descr[] = "naive_rotate: Naive baseline implementation";
void naive_rotate(int dim, pixel *src, pixel *dst) 
{
    int i, j;
 
    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(dim-1-j, i, dim)] = src[RIDX(i, j, dim)];
}

/* 
 * rotate - Your current working version of rotate
 * IMPORTANT: This is the version you will be graded on
 */
char rotate_descr[] = "rotate: Current working version";
void rotate(int dim, pixel *src, pixel *dst) 
{
    rotate_my(dim, src, dst);
}

/*********************************************************************
 * register_rotate_functions - Register all of your different versions
 *     of the rotate kernel with the driver by calling the
 *     add_rotate_function() for each test function. When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_rotate_functions() 
{
    add_rotate_function(&naive_rotate, naive_rotate_descr);   
    add_rotate_function(&rotate, rotate_descr);   
    /* ... Register additional test functions here */
}


/***************
 * SMOOTH KERNEL
 **************/

/***************************************************************
 * Various typedefs and helper functions for the smooth function
 * You may modify these any way you like.
 **************************************************************/

/* A struct used to compute averaged pixel value */
typedef struct {
    int red;
    int green;
    int blue;
    int num;
} pixel_sum;

/* Compute min and max of two integers, respectively */
static int min(int a, int b) { return (a < b ? a : b); }
static int max(int a, int b) { return (a > b ? a : b); }

/* 
 * initialize_pixel_sum - Initializes all fields of sum to 0 
 */
static void initialize_pixel_sum(pixel_sum *sum) 
{
    sum->red = sum->green = sum->blue = 0;
    sum->num = 0;
    return;
}

/* 
 * accumulate_sum - Accumulates field values of p in corresponding 
 * fields of sum 
 */
static void accumulate_sum(pixel_sum *sum, pixel p) 
{
    sum->red += (int) p.red;
    sum->green += (int) p.green;
    sum->blue += (int) p.blue;
    sum->num++;
    return;
}

/* 
 * assign_sum_to_pixel - Computes averaged pixel value in current_pixel 
 */
static void assign_sum_to_pixel(pixel *current_pixel, pixel_sum sum) 
{
    current_pixel->red = (unsigned short) (sum.red/sum.num);
    current_pixel->green = (unsigned short) (sum.green/sum.num);
    current_pixel->blue = (unsigned short) (sum.blue/sum.num);
    return;
}

/* 
 * avg - Returns averaged pixel value at (i,j) 
 */
static pixel avg(int dim, int i, int j, pixel *src) 
{
    int ii, jj;
    pixel_sum sum;
    pixel current_pixel;

    initialize_pixel_sum(&sum);
    for(ii = max(i-1, 0); ii <= min(i+1, dim-1); ii++) 
	for(jj = max(j-1, 0); jj <= min(j+1, dim-1); jj++) 
	    accumulate_sum(&sum, src[RIDX(ii, jj, dim)]);

    assign_sum_to_pixel(&current_pixel, sum);
    return current_pixel;
}

void smooth_my(int dim,pixel* src,pixel* dst){
	int r, g, b;
	int d0 = 0;
	int d1 = (dim - 1);
	int dn = (dim - 1) * dim;
	int dnn = dim * dim - 1;
	
	// 左上角 (0, 0)
	r = (int)src[d0].red + src[d0+1].red + src[dim].red + src[dim+1].red;
	g = (int)src[d0].green + src[d0+1].green + src[dim].green + src[dim+1].green;
	b = (int)src[d0].blue + src[d0+1].blue + src[dim].blue + src[dim+1].blue;
	dst[d0].red = r >> 2; dst[d0].green = g >> 2; dst[d0].blue = b >> 2;
	
	// 右上角 (0, dim-1)
	r = (int)src[d1].red + src[d1-1].red + src[d1+dim].red + src[d1+dim-1].red;
	g = (int)src[d1].green + src[d1-1].green + src[d1+dim].green + src[d1+dim-1].green;
	b = (int)src[d1].blue + src[d1-1].blue + src[d1+dim].blue + src[d1+dim-1].blue;
	dst[d1].red = r >> 2; dst[d1].green = g >> 2; dst[d1].blue = b >> 2;
	
	// 左下角 (dim-1, 0)
	r = (int)src[dn].red + src[dn+1].red + src[dn-dim].red + src[dn-dim+1].red;
	g = (int)src[dn].green + src[dn+1].green + src[dn-dim].green + src[dn-dim+1].green;
	b = (int)src[dn].blue + src[dn+1].blue + src[dn-dim].blue + src[dn-dim+1].blue;
	dst[dn].red = r >> 2; dst[dn].green = g >> 2; dst[dn].blue = b >> 2;
	
	// 右下角 (dim-1, dim-1)
	r = (int)src[dnn].red + src[dnn-1].red + src[dnn-dim].red + src[dnn-dim-1].red;
	g = (int)src[dnn].green + src[dnn-1].green + src[dnn-dim].green + src[dnn-dim-1].green;
	b = (int)src[dnn].blue + src[dnn-1].blue + src[dnn-dim].blue + src[dnn-dim-1].blue;
	dst[dnn].red = r >> 2; dst[dnn].green = g >> 2; dst[dnn].blue = b >> 2;
	
	// 顶边 (row = 0, 1 <= j < dim-1)
	// 初始窗口：j=1 时，预计算第 0, 1, 2 列的和（每列 2 个像素）
	int curr_r = 0, curr_g = 0, curr_b = 0;
	for(int j = 0; j <= 2; j++) {
	    curr_r += (int)src[j].red + src[j + dim].red;
	    curr_g += (int)src[j].green + src[j + dim].green;
	    curr_b += (int)src[j].blue + src[j + dim].blue;
	}
	dst[1].red = curr_r / 6; dst[1].green = curr_g / 6; dst[1].blue = curr_b / 6;
	
	for(int j = 2; j < dim - 1; j++) {
	    // 减去旧列 (j-2)，加上新列 (j+1)
	    curr_r += (int)src[j+1].red + src[j+1+dim].red - src[j-2].red - src[j-2+dim].red;
	    curr_g += (int)src[j+1].green + src[j+1+dim].green - src[j-2].green - src[j-2+dim].green;
	    curr_b += (int)src[j+1].blue + src[j+1+dim].blue - src[j-2].blue - src[j-2+dim].blue;
	    dst[j].red = curr_r / 6; dst[j].green = curr_g / 6; dst[j].blue = curr_b / 6;
	}

	// 左边 (col = 0, 1 <= i < dim-1)
	curr_r = curr_g = curr_b = 0;
	// 初始窗口：i=1 时，预计算第 0, 1, 2 行的第 0, 1 列像素
	for(int i = 0; i <= 2; i++) {
	    curr_r += (int)src[i*dim].red + src[i*dim + 1].red;
	    curr_g += (int)src[i*dim].green + src[i*dim + 1].green;
	    curr_b += (int)src[i*dim].blue + src[i*dim + 1].blue;
	}
	dst[dim].red = curr_r / 6; dst[dim].green = curr_g / 6; dst[dim].blue = curr_b / 6;
	
	for(int i = 2; i < dim - 1; i++) {
	    int next_row = (i + 1) * dim;
	    int prev_row = (i - 2) * dim;
	    curr_r += (int)src[next_row].red + src[next_row + 1].red - src[prev_row].red - src[prev_row + 1].red;
	    curr_g += (int)src[next_row].green + src[next_row + 1].green - src[prev_row].green - src[prev_row + 1].green;
	    curr_b += (int)src[next_row].blue + src[next_row + 1].blue - src[prev_row].blue - src[prev_row + 1].blue;
	    dst[i*dim].red = curr_r / 6; dst[i*dim].green = curr_g / 6; dst[i*dim].blue = curr_b / 6;
	}
	
	// dn 指向底边起始行 (dim-1, 0)
	int dnm = (dim - 2) * dim; // 指向倒数第二行
	
	curr_r = 0, curr_g = 0, curr_b = 0;

	// 1. 初始化第一个窗口 (j=1)：计算第 0, 1, 2 列在底部的加和
	for(int j = 0; j <= 2; j++) {
	    curr_r += (int)src[dn + j].red + src[dnm + j].red;
	    curr_g += (int)src[dn + j].green + src[dnm + j].green;
	    curr_b += (int)src[dn + j].blue + src[dnm + j].blue;
	}
	dst[dn + 1].red = curr_r / 6; 
	dst[dn + 1].green = curr_g / 6; 
	dst[dn + 1].blue = curr_b / 6;
	
	// 2. 滑动窗口处理剩下的底边像素
	for(int j = 2; j < dim - 1; j++) {
	    // 减去左侧旧列 (j-2)，加上右侧新列 (j+1)
	    int next_j = j + 1;
	    int prev_j = j - 2;
	    curr_r += (int)src[dn + next_j].red + src[dnm + next_j].red - src[dn + prev_j].red - src[dnm + prev_j].red;
	    curr_g += (int)src[dn + next_j].green + src[dnm + next_j].green - src[dn + prev_j].green - src[dnm + prev_j].green;
	    curr_b += (int)src[dn + next_j].blue + src[dnm + next_j].blue - src[dn + prev_j].blue - src[dnm + prev_j].blue;
	    
	    dst[dn + j].red = curr_r / 6;
	    dst[dn + j].green = curr_g / 6;
	    dst[dn + j].blue = curr_b / 6;
	}
	
	// d_right 指向第一行最右侧点 (0, dim-1)
	int d_right = dim - 1;
	curr_r = curr_g = curr_b = 0;
	
	// 1. 初始化第一个窗口 (i=1)：计算第 0, 1, 2 行在最右侧两列的加和
	for(int i = 0; i <= 2; i++) {
	    int row_offset = i * dim;
	    curr_r += (int)src[row_offset + d_right].red + src[row_offset + d_right - 1].red;
	    curr_g += (int)src[row_offset + d_right].green + src[row_offset + d_right - 1].green;
	    curr_b += (int)src[row_offset + d_right].blue + src[row_offset + d_right - 1].blue;
	}
	dst[dim + d_right].red = curr_r / 6;
	dst[dim + d_right].green = curr_g / 6;
	dst[dim + d_right].blue = curr_b / 6;
	
	// 2. 垂直滑动窗口处理剩下的右边像素
	for(int i = 2; i < dim - 1; i++) {
	    int next_row = (i + 1) * dim;
	    int prev_row = (i - 2) * dim;
	    
	    // 减去上方旧行 (i-2)，加上下方新行 (i+1)
	    curr_r += (int)src[next_row + d_right].red + src[next_row + d_right - 1].red 
	             - src[prev_row + d_right].red - src[prev_row + d_right - 1].red;
	    curr_g += (int)src[next_row + d_right].green + src[next_row + d_right - 1].green 
	             - src[prev_row + d_right].green - src[prev_row + d_right - 1].green;
	    curr_b += (int)src[next_row + d_right].blue + src[next_row + d_right - 1].blue 
	             - src[prev_row + d_right].blue - src[prev_row + d_right - 1].blue;
	    
	    dst[i * dim + d_right].red = curr_r / 6;
	    dst[i * dim + d_right].green = curr_g / 6;
	    dst[i * dim + d_right].blue = curr_b / 6;
	}
	
	r=g=b=0;
	curr_r=curr_g=curr_b=0;
	for(int i=0;i<=2;i++)for(int j=0;j<=2;j++){
		int idx=RIDX(i,j,dim);
		r+=src[idx].red,b+=src[idx].blue,g+=src[idx].green;
	}
	curr_r=r,curr_g=g,curr_b=b;
	int total=dim;
	for(int i=1;i<=dim-2;i++){
		for(int j=1;j<=dim-3;j++){
			dst[total+j].red=curr_r/9;
			dst[total+j].green=curr_g/9;
			dst[total+j].blue=curr_b/9;
			curr_b=curr_b-src[total-dim+j-1].blue-src[total+j-1].blue-src[total+dim+j-1].blue+src[total-dim+j+2].blue+src[total+j+2].blue+src[total+dim+j+2].blue;
			curr_g=curr_g-src[total-dim+j-1].green-src[total+j-1].green-src[total+dim+j-1].green+src[total-dim+j+2].green+src[total+j+2].green+src[total+dim+j+2].green;
			curr_r=curr_r-src[total-dim+j-1].red-src[total+j-1].red-src[total+dim+j-1].red+src[total-dim+j+2].red+src[total+j+2].red+src[total+dim+j+2].red;
		}
		dst[total+dim-2].red=curr_r/9;
		dst[total+dim-2].green=curr_g/9;
		dst[total+dim-2].blue=curr_b/9;
		if (i < dim - 2) {
	        // 减去旧行 (i-1)，加上新行 (i+2)
	        // 此时 total 是 i*dim，旧行起始是 total-dim，新行起始是 total+2*dim
	        int prev_row = total - dim;
	        int next_row = total + 2 * dim;
	        
	        // 必须更新前 3 列 (0,1,2) 的和，因为每一行起始的 curr 都是从 r,g,b 开始的
	        r = r - (src[prev_row].red   + src[prev_row+1].red   + src[prev_row+2].red)
	              + (src[next_row].red   + src[next_row+1].red   + src[next_row+2].red);
	        g = g - (src[prev_row].green + src[prev_row+1].green + src[prev_row+2].green)
	              + (src[next_row].green + src[next_row+1].green + src[next_row+2].green);
	        b = b - (src[prev_row].blue  + src[prev_row+1].blue  + src[prev_row+2].blue)
	              + (src[next_row].blue  + src[next_row+1].blue  + src[next_row+2].blue);
	              
	        total += dim; // 指向下一行
	        curr_r = r; curr_g = g; curr_b = b;
	    }
	}
}

/*
 * naive_smooth - The naive baseline version of smooth 
 */
char naive_smooth_descr[] = "naive_smooth: Naive baseline implementation";
void naive_smooth(int dim, pixel *src, pixel *dst) 
{
    int i, j;

    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(i, j, dim)] = avg(dim, i, j, src);
}

/*
 * smooth - Your current working version of smooth. 
 * IMPORTANT: This is the version you will be graded on
 */
char smooth_descr[] = "smooth: Current working version";
void smooth(int dim, pixel *src, pixel *dst) 
{
    smooth_my(dim, src, dst);
}


/********************************************************************* 
 * register_smooth_functions - Register all of your different versions
 *     of the smooth kernel with the driver by calling the
 *     add_smooth_function() for each test function.  When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_smooth_functions() {
    add_smooth_function(&smooth, smooth_descr);
    add_smooth_function(&naive_smooth, naive_smooth_descr);
    /* ... Register additional test functions here */
}

