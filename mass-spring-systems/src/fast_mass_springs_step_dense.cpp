#include "fast_mass_springs_step_dense.h"
#include <igl/matlab_format.h>

void fast_mass_springs_step_dense(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & E,
  const double k,
  const Eigen::VectorXi & b,
  const double delta_t,
  const Eigen::MatrixXd & fext,
  const Eigen::VectorXd & r,
  const Eigen::MatrixXd & M,
  const Eigen::MatrixXd & A,
  const Eigen::MatrixXd & C,
  const Eigen::LLT<Eigen::MatrixXd> & prefactorization,
  const Eigen::MatrixXd & Uprev,
  const Eigen::MatrixXd & Ucur,
  Eigen::MatrixXd & Unext)
{
// Conduct a single step of the "Fast Simulation of Mass-Spring Systems" method.
//
// Inputs: 
//   V  #V by 3 list of **rest** vertex positions
//   E  #E by 2 list of edge indices into rows of V
//   k  spring stiffness
//   b  #b list of indices of fixed vertices as indices into rows of V
//   delta_t  time step in seconds
//   fext  #V by 3 list of external forces
//   r  #E list of edge lengths
//   M  #V by #V mass matrix
//   A  #E by #V signed incidence matrix
//   C  #b by #V selection matrix
//   prefactorization  LLT prefactorization of energy's quadratic matrix
//   Uprev  #V by 3 list of previous vertex positions (at time t-∆t)
//   Ucur  #V by 3 list of current vertex positions (at time t)
// Outputs:
//   Unext #V by 3 list of next vertex positions (at time t+∆t)
  double w = 1e10;
  Eigen::MatrixXd d = Eigen::MatrixXd::Zero(E.rows(), 3);
  Eigen::MatrixXd y = 1.0 / (delta_t * delta_t) * M * (2 * Ucur - Uprev) + fext + w * C.transpose() * C * V;

  Unext = Ucur;
  for (int iter = 0; iter < 50; iter++)
  {
    // local step
    for (int i = 0; i < E.rows(); i++) {
      d.row(i) = (Unext.row(E(i, 0)) - Unext.row(E(i, 1))).normalized() * r[i];
    }
    
    // global step
    const Eigen::MatrixXd l = k * A.transpose() * d + y;
    Unext = prefactorization.solve(l);
  }
}
