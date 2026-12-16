/*** EXPONENTIAL REGRESSION ***/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAXLEN  64
#define MAXN   512
#define EPS    1e-3
#define END    2.0
#define SQR(x) ((x) * (x))
#define SKIPBLANKS(s) while (*s == ' ') s++
#define SKIPFLOAT(s) while (isdigit(*s) || *s == '-' || *s == '.') ++s

static void   readData    (char *filename);
static double error       (double a, double b);
static void   enumerate   (double *a, double *b);
static double adjust      (double b);

static double x[MAXN], y[MAXN];
static int    n = 0;

/* ================================== */

int main (int argc, char *argv[])
{
  double a, b;

  if (argc < 2 || argc > 3)
  {
    printf("USAGE: %s { <file> | - } [<b>]\n", argv[0]);

    printf("\n(x,y) pairs are read from file <file> or stdin if - is given\n");
    printf("as the file name. The file format is one pair per line, given\n");
    printf("as the two numbers x and y separated by a blank space.\n");
    printf("Given <b>, only the value a in f(x) = a * exp(b * x) is adjusted\n");
    printf("to minimise the error.\n");

    exit(2);
  }

  readData(argv[1]);

  if (argc == 2)
    enumerate(&a,&b);
  else
  {
    b = atof(argv[2]);
    a = adjust(b);
  }

  printf("y = %e * exp(%e * x)    E = %e\n", a, b, error(a,b)); 

  /*** LAST LINE OF OUTPUT, USED TO OBTAIN RESULTS WITH tail -1 ***/
  printf("%e %e\n", a, b);

  exit(0);
}

/* --- READ DATA --- */
static void readData (char *filename)
{
  char line[MAXLEN], *s;
  FILE *fp = (strcmp(filename,"-") == 0) ? stdin : fopen(filename,"r");

  if (fp == NULL)
  {
    printf("\nERROR: can't read file \"%s\"\n", filename);
    exit(1);
  }

  while (fgets(line,MAXLEN,fp))
  {
    s = line;
    SKIPBLANKS(s);

    if (*s == '\0' || *s == '\n')
      continue;

    if (!isdigit(*s) && *s != '-')
    {
      printf("WARNING: line ignored: %s", line);
      continue;
    }

    if (n >= MAXN)
    {
      printf("\nERROR: too many (x,y) pairs (--> MAXN)\n");
      exit(1);
    }

    x[n] = atof(s);

    SKIPFLOAT(s);
    SKIPBLANKS(s);

    y[n] = atof(s);

    if (y[n] < 0.0)
      continue;

    ++n;
  }

  if (fp != stdin)
    fclose(fp);

  if (n == 0)
  {
    printf("no data\n");
    exit(1);
  }
}

/* --- ERROR --- */
static double error (double a, double b)
{
  double z, sumsq = 0.0;
  int    i;

  for (i = 0; i < n; i++)
  {
    z = a * exp(b * x[i]);

    sumsq += SQR(z - y[i]);
  }

  return sumsq;
}

/* --- ENUMERATE --- */
static void enumerate (double *a, double *b)
{
  double e, triale, triala, trialb;

  *b = trialb = 0.0;
  *a = adjust(*b);
  e  = error(*a,*b);

  do
  {
    trialb += EPS;
    triala = adjust(trialb);
    triale = error(triala,trialb);

    if (triale < e)
    {
      e  = triale;
      *a = triala;
      *b = trialb;
    }
  }
  while (trialb < END);
}

/* --- ADJUST --- */
static double adjust (double b)
{
  double sum1 = 0.0, sum2 = 0.0;
  int    i;

  for (i = 0; i < n; i++)
  {
    sum1 += exp(b * x[i]) * y[i];
    sum2 += exp(2.0 * b * x[i]);
  }

  return sum1 / sum2;
}
