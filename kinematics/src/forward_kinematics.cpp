#include "forward_kinematics.h"
#include "euler_angles_to_transform.h"
#include <functional> // std::function

void forward_kinematics(
  const Skeleton & skeleton,
  std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > & T)
{
// Compute the deformations (tranformations from rest pose) for each node in a
// forward kinematics hiearchy (reading each node's relative transformation from
// rest).

  T.resize(skeleton.size(),Eigen::Affine3d::Identity());

  // cpp lambda reference from whitelist: https://en.cppreference.com/cpp/language/lambda
  std:: function<Eigen::Affine3d(int)> kinematics_recurse =
    [&skeleton, &kinematics_recurse](int i) -> Eigen::Affine3d {

    Eigen::Affine3d curr = Eigen::Affine3d::Identity();

    if (skeleton[i].parent_index != -1) {
      curr = kinematics_recurse(skeleton[i].parent_index);
    }

    // reverse order:
    // undo map from canonical to rest
    // rotate by relative rotation
    // map back to rest
    curr = curr * skeleton[i].rest_T * euler_angles_to_transform(skeleton[i].xzx) *
      skeleton[i].rest_T.inverse();

    return curr;
  };
  
  for (int i = 0; i < skeleton.size(); i++) {
  	T[i] = kinematics_recurse(i);
  }
}
