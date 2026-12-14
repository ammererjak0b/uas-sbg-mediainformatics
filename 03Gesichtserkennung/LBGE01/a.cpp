/*
- AUTHOR: Jakob Ammerer
- TASK: LBGE01a)
- TODO:
    Erweitere LBGE00 b): rote Rechtecke nur um Gesichter. cv::CascadeClassifier mit
    /usr/local/share/opencv4/haarcascades/haarcascade_frontalface_alt.xml (hartkodiert). 
    Alle Verzögerungen/Wartezeiten entfernen.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation 
  s
- SOURCES:
   -[0]: docs.opencv.org/3.4.20/db/d28/tutorial_cascade_classifier.html (mostly used code from this tutorial)
   -[1]: https://docs.rs/opencv/latest/opencv/highgui/fn.poll_key.html (pollKey Vorschlag kam von Jonas Kreibich)

- NOTES:

*/

#include <iostream>
#include "opencv2/core.hpp"
#include "opencv2/videoio.hpp" // VideoCapture
#include "opencv2/highgui.hpp" // imshow, waitKey
#include "opencv2/imgproc.hpp" // rectangle
#include "opencv2/objdetect.hpp" // CascadeClassifier

void detectAndDisplay(cv::Mat frame, cv::CascadeClassifier &faceCascade, const cv::Scalar &color, const int lineThickness);

int main(const int argc, const char * const argv[])
{
  if(argc != 2){
    std::cerr << "Usage: <path_to_image>" << std::endl;
    return 1;
  }

  const cv::Scalar red(0, 0, 255); // BGR, not RGB
  const int lineThickness = 1;
  
  std::string pathToFile = argv[1];
  cv::Mat frame;
  cv::VideoCapture cap;
  
  const std::string cascadePath = "/usr/local/share/opencv4/haarcascades/haarcascade_frontalface_alt.xml";
  cv::CascadeClassifier faceCascade;

  cap.open(pathToFile); // open file
  
  // check if open was success
  if(!(cap.isOpened())){
    std::cerr << "Error: Could not open file" << std::endl;
    return 2;
  }
  
  if(!faceCascade.load(cascadePath)){ // false file missing or
    std::cerr << "Error: Could not load cascade" << std::endl;
    return 3;
  }

  for (;;){ 
      // wait for a new frame from camera and store it into 'frame'
      cap.read(frame);

      // check if we succeeded
      if (frame.empty()) {
        std::cerr << "Warning: blank frame grabbed\n";
        break;
      }  

      // currently too slow for the next frame to show (longer then FrameDuration) 
      // which causes a lag inbetween frames cause i assume it has to wait for the detection to finish.
      // now it waits per frame until the face recognition is finished and does not wait for the Frameduration anymore. (which still causes lag)
      detectAndDisplay(frame, faceCascade, red, lineThickness); // finds faces, draws squares, shows fram

      // show live and wait for a key with timeout long enough to show images
      cv::imshow("Live", frame);

      // [1]: pollKey to remove the wait time we had before, which now just plays frame per frame howeverlong the face detection takes.
      // so now it is NOT realtime anymore. Idea for pollKey(); was from Jonas Kreibich
      if (cv::pollKey() >= 0){ 
        break;
      }  
  }
  
  return 0;
}

// [0] used the code example form docu, with my adjustments. without eye detection part.
void detectAndDisplay(cv::Mat frame, cv::CascadeClassifier &faceCascade, const cv::Scalar &color, const int lineThickness) {
    cv::Mat frame_gray;
    cv::cvtColor( frame, frame_gray, cv::COLOR_BGR2GRAY );
    cv::equalizeHist( frame_gray, frame_gray );

    //-- Detect faces
    std::vector<cv::Rect> faces;   
    faceCascade.detectMultiScale( frame_gray, faces );

    for (const cv::Rect &face : faces)
    {
        const cv::Rect faceSquare( face.x, face.y, face.width, face.width ); // side = face width, so always a square
        cv::rectangle( frame, faceSquare, color, lineThickness );
    }
}