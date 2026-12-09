#include "fast_mass_springs_precomputation_sparse.h"
#include "signed_incidence_matrix_sparse.h"
#include <vector>

bool fast_mass_springs_precomputation_sparse(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXd & m,
  const Eigen::VectorXi & b,
  const double delta_t,
  Eigen::VectorXd & r,
  Eigen::SparseMatrix<double>  & M,
  Eigen::SparseMatrix<double>  & A,
  Eigen::SparseMatrix<double>  & C,
  Eigen::SimplicialLLT<Eigen::SparseMatrix<double> > & prefactorization)
{
  std::vector<Eigen::Triplet<double> > ijv;
  const int n = V.rows();

  r = Eigen::VectorXd::Zero(E.rows());

  for (int i = 0; i < E.rows(); i++) {
    r[i] = (V.row(E(i, 0)) - V.row(E(i, 1))).norm();
  }

  for(int i = 0; i < n; i ++) {
    ijv.emplace_back(i, i, m[i]);
  }

  M.resize(n, n);
  M.setFromTriplets(ijv.begin(), ijv.end());
  
  signed_incidence_matrix_sparse(V.rows(), E, A);
  ijv.clear();

  for (int i = 0; i < b.rows(); i ++) {
    ijv.emplace_back(i, b[i], 1);
  }

  C.resize(b.rows(), n);
  C.setFromTriplets(ijv.begin(), ijv.end());

  double w = 1e10;
  Eigen::SparseMatrix<double> Q = k * A.transpose() * A + 1.0 / (delta_t * delta_t) * M + C.transpose() * C * w;
  
  prefactorization.compute(Q);
  return prefactorization.info() != Eigen::NumericalIssue;
}
