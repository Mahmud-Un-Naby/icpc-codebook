/* Description: To get all uniquely determined values of $x$ back from SolveLinear, make the following changes:
 * Status: tested on kattis:equationsolverplus, stress-tested */
#include "SolveLinear.h"
rep(j, 0, n)if (j != i)x.assign(m, undefined);
rep(i, 0, rank) {
  rep(j, rank, m)if (fabs(A[i][j])>eps)goto fail;
  x[col[i]] = b[i] / A[i][i];
  fail:;
}
