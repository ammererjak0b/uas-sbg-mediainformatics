/*
- AUTHOR: Jakob Ammerer
- TASK: LBGE00b)
- TODO:
    Erweitere a): 123x123 px rot umrahmtes Rechteck in die Mitte jedes Frames. Zweites Rechteck darin: im ersten Frame gleich groß, im letzten Frame minimal klein, dazwischen gleichmäßig schrumpfend.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation 
  
- SOURCES:
  -[0]: LB01 Open CV for rectangles

- NOTES:

*/

#include <iostream>
#include "opencv2/core.hpp"
#include "opencv2/videoio.hpp" // VideoCapture
#include "opencv2/highgui.hpp" // imshow, waitKey
#include "opencv2/imgproc.hpp" // rectangle

void drawCenteredSquare(cv::Mat &frame, const int size, const cv::Scalar &color, const int lineThickness); 

int main(const int argc, const char * const argv[])
{
  if(argc != 2){
    std::cerr << "Usage: <path_to_image>" << std::endl;
    return 1;
  }
  
  const cv::Scalar red(0, 0, 255); // BGR, not RGB
  const int outerSize = 123; // fixed size px (task00b)
  const int minimalSize = 1; // smallest px
  const int lineThickness = 1;
 
  std::string pathToFile = argv[1];
  cv::Mat frame;
  cv::VideoCapture cap;
  cap.open(pathToFile); // open file
  
  // check if open was success
  if(!(cap.isOpened())){
    std::cerr << "Error: Could not open file" << std::endl;
    return 2;
  }

  // [1] [1.1] possible params. used fps and and framcount to get the duration.
  auto fps = cap.get(cv::CAP_PROP_FPS);
  auto frameCount = cap.get(cv::CAP_PROP_FRAME_COUNT);
  std::size_t delayInMilliseconds = 1000 / fps;
  int frameIndex = 0;

  for (;;){ 
      // wait for a new frame from camera and store it into 'frame'
      cap.read(frame);

      // check if we succeeded
      if (frame.empty()) {
        std::cerr << "Warning: blank frame grabbed\n";
        break;
      }  

      drawCenteredSquare(frame, outerSize, red, lineThickness); // outer, always 123

      // inner rectangle, 123 at first frame -> 1 at last frame, same step per frame
      double progress = frameIndex / (frameCount - 1); // 0.0 first frame, 1.0 last frame
      int innerSize = outerSize - (outerSize - minimalSize) * progress;
      drawCenteredSquare(frame, innerSize, red, lineThickness);
      frameIndex++; // next frame

      // show live and wait for a key with timeout long enough to show images
      cv::imshow("Live", frame);
      if (cv::waitKey(delayInMilliseconds) >= 0){  
        break;
      }  

  }
  
  return 0;
}
// draws a square with side length "size" into the middle of "frame"
void drawCenteredSquare(cv::Mat &frame, const int size, const cv::Scalar &color, const int lineThickness){
  const cv::Point center(frame.cols / 2, frame.rows / 2); // middle of frame
  const cv::Point topLeft(center.x - size / 2, center.y - size / 2);
  const cv::Point bottomRight(topLeft.x + size - 1, topLeft.y + size - 1); // -1: corner pixel counts
  cv::rectangle(frame, topLeft, bottomRight, color, lineThickness);
}