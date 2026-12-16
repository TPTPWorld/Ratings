#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main (int argc, char *argv[])
{
  double aOld, bOld, aNew, bNew, HWI;
  double tNewUpByHWI,tOldReqFornNew,HWIReqFornNew;
  double tOldDownByHWI,tNewReqFornOld,HWIReqFornOld;
  double tOldUpByHWI,tNewDownByHWI;
  int    nOld, nNew, tOld, tNew;
  int    nOldIntNewUpByHWI,nNewIntOldDownByHWI;
  int    nOldIntOldUpByHWI,nNewIntNewDownByHWI;

  if (argc != 10)
  {
    printf("%s: Auxiliary program used by atpprogress.\n", argv[0]);
    exit(1);
  }

  aOld = atof(argv[1]);
  bOld = atof(argv[2]);
  nOld = atoi(argv[3]);
  tOld = atoi(argv[4]);
  aNew = atof(argv[5]);
  bNew = atof(argv[6]);
  nNew = atoi(argv[7]);
  tNew = atoi(argv[8]);
  HWI = atof(argv[9]);

  tNewUpByHWI      = HWI * (double) tNew;
  nOldIntNewUpByHWI= (int)ceil((log(tNewUpByHWI) - log(aOld)) / bOld);
  tOldReqFornNew   = aOld * exp(bOld * (double) nNew);
  HWIReqFornNew    = tOldReqFornNew / (double) tNew;

  printf("solved by old system in %6d s * %7.2f = %6.0f s : %4d (%d + %d)\n",
tNew, HWI, tNewUpByHWI, nOldIntNewUpByHWI, nNew, nOldIntNewUpByHWI-nNew);
  printf("solved by old system in %6d s * %7.2f = %6.0f s : %4d\n",
tNew, HWIReqFornNew, tOldReqFornNew, nNew);

  tOldDownByHWI    = (double) tOld / HWI;
  nNewIntOldDownByHWI = (int)ceil((log(tOldDownByHWI) - log(aNew)) / bNew);
  tNewReqFornOld   = aNew * exp(bNew * (double) nOld);
  HWIReqFornOld    = (double) tOld / tNewReqFornOld;

  printf("solved by new system in %6d s / %7.2f = %6.0f s : %4d (%d + %d)\n",
tOld, HWI, tOldDownByHWI, nNewIntOldDownByHWI, nOld, nNewIntOldDownByHWI-nOld);
  printf("solved by new system in %6d s / %7.2f = %6.0f s : %4d\n",
tOld, HWIReqFornOld, tNewReqFornOld, nOld);

  tOldUpByHWI      = HWI * (double) tOld;
  tNewDownByHWI    = (double) tNew / HWI;
  nOldIntOldUpByHWI= (int)ceil((log(tOldUpByHWI) - log(aOld)) / bOld);
  nNewIntNewDownByHWI = (int)ceil((log(tNewDownByHWI) - log(aNew)) / bNew);

  printf("solved by old system in %6d s * %7.2f = %6.0f s : %4d (%d + %d)\n",
tOld, HWI, tOldUpByHWI, nOldIntOldUpByHWI, nOld, nOldIntOldUpByHWI-nOld);
  printf("solved by new system in %6d s / %7.2f = %6.0f s : %4d (%d + %d)\n",
tNew, HWI, tNewDownByHWI, nNewIntNewDownByHWI, nNew, nNewIntNewDownByHWI-nNew);

  exit(0);
}
