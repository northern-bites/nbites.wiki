/**
 * @class QtDemo
 *
 * Example of the "assignment" on Qt in the newbie tutorial
 *
 * @author Brian Jacobel
 */

#pragma once

#include <QWidget>
#include <QtGui>
#include <vector>
#include <boost/shared_ptr.hpp>

#include "man/memory/Memory.h"
#include "man/vision/Vision.h"

#include "man/corpus/offlineconnect/OfflineImageTranscriber.h"
#include "image/ThresholdedImage.h"
#include "image/BMPYUVImage.h"
#include "image/VisualInfoImage.h"
#include "data/RobotMemoryManager.h"
#include "ChannelImageViewer.h"
#include "MObjectViewer.h"

namespace qtool {
namespace viewer {

class QtDemo : public QMainWindow {
    Q_OBJECT

public:
    QtDemo(data::RobotMemoryManager::const_ptr memoryManager);

signals:
    void imagesUpdated();

public slots:
    void update();


private:
    data::RobotMemoryManager::const_ptr memoryManager;

    image::ThresholdedImage* topVisionImage;
    image::ThresholdedImage* bottomVisionImage;
    BMPImageViewer* topVisionView;
    BMPImageViewer* bottomVisionView;

    boost::shared_ptr<Vision> vision;
    boost::shared_ptr<NaoPose> pose;
    boost::shared_ptr<Speech> speech;
    boost::shared_ptr<Sensors> sensors;
    man::memory::MVision::ptr offlineMVision;

    MObjectViewer* offlineVisionView;

    boost::shared_ptr<man::memory::proto::PRawImage> topRawImage;
    boost::shared_ptr<man::memory::proto::PRawImage> bottomRawImage;
    man::corpus::OfflineImageTranscriber::ptr imageTranscribe;
};

}
}
