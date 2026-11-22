#include "transformed_tips.h"
#include "forward_kinematics.h"

Eigen::VectorXd transformed_tips(
  const Skeleton & skeleton, 
  const Eigen::VectorXi & b)
{
// Compute the positions of specified bone "tips" (e.g., where the bone
// connects to its children; as opposed to "tails", where the bone connects to
// its parent) _after_ evaluating the forward kinematics chain in the given
// skeleton.
//
// Inputs:
//   skeleton  #bones list of bones with relative transformations stored in .xzx
//   b  #b list of indices into skelton of endpoints to compute
// Returns  #b*3 vector of transformed tip positions 

  Eigen::VectorXd tips(3*b.size());

  std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > T;
  forward_kinematics(skeleton, T);

  for (int i = 0; i < b.size(); i++) {
    int b_i = b[i];
    
    Eigen::Vector3d transformed_tip = T[b_i] * skeleton[b_i].rest_T * 
    	Eigen::Vector3d(skeleton[b_i].length, 0, 0);
    
    tips[i * 3] = transformed_tip[0];
    tips[i * 3 + 1] = transformed_tip[1];
    tips[i * 3 + 2] = transformed_tip[2];
  }

  return tips;
}
