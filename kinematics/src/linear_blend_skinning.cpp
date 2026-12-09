#include "linear_blend_skinning.h"

void linear_blend_skinning(
  const Eigen::MatrixXd & V,
  const Skeleton & skeleton,
  const std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > & T,
  const Eigen::MatrixXd & W,
  Eigen::MatrixXd & U)
{
// Given a mesh with vertices in their rest positions, a skeleton, bone
// transformations, and per-vertex weights, compute the linear blend skinning
// deformation.
  
  int num_v = V.rows();
  U.resize(num_v, 3);

  for (int i = 0; i < num_v; i++) {
    Eigen::Vector3d u = Eigen::Vector3d::Zero();
    Eigen::Vector3d p = V.row(i).transpose();

    for(int j = 0; j < skeleton.size(); j++){

      // if bone has weights
      if(skeleton[j].weight_index != -1) {
        u += W(i, skeleton[j].weight_index) * ((T[j]) * p);
      }
    }

    U.row(i) << u[0], u[1], u[2];
  }
}
