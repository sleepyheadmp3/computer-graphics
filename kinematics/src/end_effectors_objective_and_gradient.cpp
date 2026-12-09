#include "end_effectors_objective_and_gradient.h"
#include "transformed_tips.h"
#include "kinematics_jacobian.h"
#include "copy_skeleton_at.h"
#include <iostream>

void end_effectors_objective_and_gradient(
  const Skeleton & skeleton,
  const Eigen::VectorXi & b,
  const Eigen::VectorXd & xb0,
  std::function<double(const Eigen::VectorXd &)> & f,
  std::function<Eigen::VectorXd(const Eigen::VectorXd &)> & grad_f,
  std::function<void(Eigen::VectorXd &)> & proj_z)
{
// Given a skeleton and a list of end-effector constraints, construct function
// handles that will compute:
//    the least-squares objective value,
//    the least-squares objective gradient, and
//    project a potential solution onto a feasible solution (within joint limit
//    bounds).
//
// Inputs:
//   skeleton  #bones list of bones
//   b  #b list of indices into skeleton of end-effector constraints
//   xb0  3*#b list of end-effector positions, ordered as [x0 y0 z0 x1 y1 z1 …]
// Outputs:
//   f  function handle that computes the least-squares objective value given a
//     #bones list of Euler angles 
//   grad_f  function handle that computes the least-squares objective gradient
//     given a #bones list of Euler angles 
//   proj_z  function handle that projects a given set of Euler angles onto the
//     input skeleton's joint angles
//   
  f = [&](const Eigen::VectorXd & A)->double
  {
    double square_dist = 0.0;
    Skeleton new_skeleton = copy_skeleton_at(skeleton, A);
    Eigen::VectorXd posed_tip = transformed_tips(new_skeleton, b);

    for(int i = 0; i < b.rows(); i++){

      Eigen::VectorXd l_2 = Eigen::Vector3d(posed_tip[i * 3] - xb0[i * 3], 
        posed_tip[i * 3 + 1] - xb0[i * 3 + 1], 
        posed_tip[i * 3 + 2] - xb0[i * 3 + 2]);

      double l_2norm = l_2.squaredNorm();
      square_dist = square_dist + l_2norm;
    }
      
    return square_dist;
  };



  grad_f = [&](const Eigen::VectorXd & A)->Eigen::VectorXd
  {
    Eigen::MatrixXd jacobian;
    Eigen::VectorXd gradient = Eigen::VectorXd::Zero(A.rows());
    Skeleton new_skeleton = copy_skeleton_at(skeleton, A);
    Eigen::VectorXd posed_tip = transformed_tips(new_skeleton, b);
      
    kinematics_jacobian(new_skeleton, b, jacobian);
      
    for (int i = 0; i < b.rows() * 3; i++) {
      gradient += (2 * (posed_tip(i) - xb0(i)) * jacobian.row(i).transpose());
    }
    return gradient;
  };



  proj_z = [&](Eigen::VectorXd & A)
  {
   for (int i = 0; i < skeleton.size(); i++) {
      A[i * 3] = std::max(skeleton[i].xzx_min[0], std::min(skeleton[i].xzx_max[0], A[i * 3]));
      A[i * 3 + 1] = std::max(skeleton[i].xzx_min[1], std::min(skeleton[i].xzx_max[1], A[i * 3 + 1]));
      A[i * 3 + 2] = std::max(skeleton[i].xzx_min[2], std::min(skeleton[i].xzx_max[2], A[i * 3 + 2]));
    }
  };
}
