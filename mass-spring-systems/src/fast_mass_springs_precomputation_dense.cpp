#include "fast_mass_springs_precomputation_dense.h"
#include "signed_incidence_matrix_dense.h"
#include <Eigen/Dense>

bool fast_mass_springs_precomputation_dense(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXd & m,
  const Eigen::VectorXi & b,
  const double delta_t,
  Eigen::VectorXd & r,
  Eigen::MatrixXd & M,
  Eigen::MatrixXd & A,
  Eigen::MatrixXd & C,
  Eigen::LLT<Eigen::MatrixXd> & prefactorization)
{

  // Precompute matrices and factorizations necessary for the "Fast Simulation of
// Mass-Spring Systems" method.
//
// Inputs: 
//   V  #V by 3 list of vertex positions
//   E  #E by 2 list of edge indices into rows of V
//   k  spring stiffness
//   m  #V list of masses 
//   b  #b list of "pinned"/fixed vertices as indices into rows of V
//   delta_t  time step in seconds
// Outputs:
//   r  #E list of edge lengths
//   M  #V by #V mass matrix
//   A  #E by #V signed incidence matrix
//   C  #b by #V selection matrix
//   prefactorization  LLT prefactorization of energy's quadratic matrix

  r = Eigen::VectorXd::Zero(E.rows());

  for (int i = 0; i < E.rows(); i++) {
    r[i] = (V.row(E(i, 0)) - V.row(E(i, 1))).norm();
  }

  M = Eigen::MatrixXd::Zero(V.rows(), V.rows());
  for(int i = 0; i < V.rows(); i ++) {
    M(i, i) = m[i];
  }
  
  signed_incidence_matrix_dense(V.rows(), E, A);

  C = Eigen::MatrixXd::Zero(b.rows(), V.rows());
  for (int i = 0; i < b.rows(); i ++) {
    C(i, b[i]) = 1;
  }

  double w = 1e10;
  Eigen::MatrixXd Q = k * A.transpose() * A + 1.0 / (delta_t * delta_t) * M + C.transpose() * C * w;
  
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}
