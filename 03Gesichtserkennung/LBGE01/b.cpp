/*
- AUTHOR: Jakob Ammerer
- TASK: LBGE01b)
- TODO:
    Modifiziere a): Objekterkennung deutlich schneller, mind. 1 Parameter der Erkennungsfunktion (DetectMultiScale)ändern. Erkennungsrate nicht deutlich geringer.

- AI USAGE: Claude Sonnet 5.5
  -[AI-0]: TODO Statement, Header creation 
  -[AI-1]: Code to measure the speed (@jakob see in documentation). This code is not in the final "abgabe" because it was for debugging and testing the diffrent params.
           It was made with: std::chrono::steady_clock wrapped around the funct<ion. This approach was inspired by Leon Angerer

- SOURCES:
  - [0]: https://docs.opencv.org/3.4.20/d1/de5/classcv_1_1CascadeClassifier.html#aaf8181cb63968136476ec4204ffca498 Detect Mutli Scale
  - [1]: https://stackoverflow.com/questions/20801015/recommended-values-for-opencv-detectmultiscale-parameters recommendations for better params. There is also a good description for each param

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

    // [1] now here is where we improve the face detection algorithm     
    // i choose those params based on visual expirience and on the comments on the thread linked above under [1]
    // - Erkennung wesentlich schlechter als a)
    const double scaleFactor = 1.3; // choose this because it should be faster then the default value 
    const int minNeighbors = 3; // je kleiner desto mehr FP weil mehr treffer sind.
    const cv::Size minSize = cv::Size(75,75); 

    faceCascade.detectMultiScale(frame_gray, faces, scaleFactor, minNeighbors, 0, minSize); // 0 = flags, not used for this cascade

    for (const cv::Rect &face : faces)
    {
        const cv::Rect faceSquare( face.x, face.y, face.width, face.width ); // side = face width, so always a square
        cv::rectangle( frame, faceSquare, color, lineThickness ); 
    }
}