#include "catmull_rom_interpolation.h"
#include <Eigen/Dense>

Eigen::Vector3d catmull_rom_interpolation(
    const std::vector<std::pair<double, Eigen::Vector3d>> &keyframes,
    double t)
{
  // Interpolate a given set of 3d vector keyframes (e.g., of Euler angles) at a
  // time t using a Catmull-Rom spline.
  //
  // Inputs:
  //   keyframes  #keyframes list of pairs of key-times and key-values sorted in
  //     ascending order of key-time
  //   t  query time
  // Returns inteprolated value at time t

  if (keyframes.size() == 0)
  {
    return Eigen::Vector3d(0, 0, 0);
  }
  if (keyframes.size() == 1)
  {
    return keyframes[0].second;
  }

  t = std::fmod(t, keyframes[keyframes.size() - 1].first);

  int curr = 0;
  while (std::max(keyframes[curr].first, t) == t)
  {
    curr++;
  }

  // linear interpolation for ends
  if (curr - 2 < 0 || curr == keyframes.size() - 1)
  {

    double time_diff = keyframes[curr].first - t;
    double frame_diff = keyframes[curr].first - keyframes[curr - 1].first;

    t = time_diff / frame_diff;
    Eigen::Vector3d ret = t * keyframes[curr - 1].second + (1 - t) * keyframes[curr].second;
    return ret;
  }

  Eigen::Vector3d p0, p1, p2, p3, x1, x2, x3, y1, y2;
  double t0, t1, t2, t3;

  t0 = keyframes[curr - 2].first;
  t1 = keyframes[curr - 1].first;
  t2 = keyframes[curr].first;
  t3 = keyframes[curr + 1].first;
  t = t - t0;
  t1 = t1 - t0;
  t2 = t2 - t0;
  t3 = t3 - t0;
  t0 = 0.0;

  p0 = keyframes[curr - 2].second;
  p1 = keyframes[curr - 1].second;
  p2 = keyframes[curr].second;
  p3 = keyframes[curr + 1].second;

  // reference: https://en.wikipedia.org/wiki/Catmull%E2%80%93Rom_spline
  x1 = ((t1 - t) / (t1 - t0)) * p0 + ((t - t0) / (t1 - t0)) * p1;
  x2 = ((t2 - t) / (t2 - t1)) * p1 + ((t - t1) / (t2 - t1)) * p2;
  x3 = ((t3 - t) / (t3 - t2)) * p2 + ((t - t2) / (t3 - t2)) * p3;

  y1 = ((t2 - t) / (t2 - t0)) * x1 + ((t - t0) / (t2 - t0)) * x2;
  y2 = ((t3 - t) / (t3 - t1)) * x2 + ((t - t1) / (t3 - t1)) * x3;

  return ((t2 - t) / (t2 - t1)) * y1 + ((t - t1) / (t2 - t1)) * y2;
}
