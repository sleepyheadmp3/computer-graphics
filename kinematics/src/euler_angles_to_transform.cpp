#include "euler_angles_to_transform.h"

Eigen::Affine3d euler_angles_to_transform(
  const Eigen::Vector3d & xzx)
{
// Construct a rotation matrix (as a 4x4 transformation) given a set of Euler
// angles.
// Returns 3d Eigen Affine transformation.

// x-y-x = twist-bend-twist
// reference from whitelist: https://libeigen.gitlab.io/eigen/docs-nightly/classEigen_1_1AngleAxis.html

  float r = EIGEN_PI / 180.0;

  Eigen::Affine3d A;
  Eigen::Affine3d B;
  Eigen::Affine3d C;

  A = Eigen::AngleAxisd(xzx[0] * r, Eigen::Vector3d::UnitX());
  B = Eigen::AngleAxisd(xzx[1] * r, Eigen::Vector3d::UnitZ());
  C = Eigen::AngleAxisd(xzx[2] * r, Eigen::Vector3d::UnitX());

  return C * B * A;
}
