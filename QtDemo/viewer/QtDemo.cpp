
#include "QtDemo.h"
#include "Camera.h"
#include "ClassHelper.h"
#include <vector>

namespace qtool {
namespace viewer {

using namespace data;
using boost::shared_ptr;
using namespace man::memory;
using namespace man::corpus;
using namespace qtool::image;

QtDemo::QtDemo(RobotMemoryManager::const_ptr memoryManager) :
	memoryManager(memoryManager),
	speech(new Speech()),
	sensors(new Sensors(speech)),
	bottomRawImage(new proto::PRawImage()),
	topRawImage(new proto::PRawImage())
{

    offlineMVision = MVision::ptr(new MVision());

    pose = shared_ptr<NaoPose> (new NaoPose(sensors));
    vision = shared_ptr<Vision> (new Vision(pose, offlineMVision));

    imageTranscribe = OfflineImageTranscriber::ptr
        (new OfflineImageTranscriber(sensors,
                                     memoryManager->getMemory()->
                                     get<MRawImages>()));

    bottomRawImage->set_width(AVERAGED_IMAGE_WIDTH);
    bottomRawImage->set_height(AVERAGED_IMAGE_HEIGHT);
    topRawImage->set_width(AVERAGED_IMAGE_WIDTH);
    topRawImage->set_height(AVERAGED_IMAGE_HEIGHT);

    bottomRawImage->mutable_image()->assign(AVERAGED_IMAGE_SIZE, 0);
    topRawImage->mutable_image()->assign(AVERAGED_IMAGE_SIZE, 0);


	//*** RAW IMAGE STUFF ***//
    MRawImages::const_ptr rawImages = memoryManager->getMemory()->get<MRawImages>();

    FastYUVToBMPImage* rawTopBMP = new FastYUVToBMPImage(rawImages, Camera::TOP, this);
    FastYUVToBMPImage* rawBottomBMP = new FastYUVToBMPImage(rawImages, Camera::BOTTOM, this);

    BMPImageViewer *bottomImageViewer = new BMPImageViewer(rawBottomBMP, this);
    BMPImageViewer *topImageViewer = new BMPImageViewer(rawTopBMP, this);

    connect(this, SIGNAL(imagesUpdated()), bottomImageViewer, SLOT(updateView()));
    connect(this, SIGNAL(imagesUpdated()), topImageViewer, SLOT(updateView()));

	memoryManager->connectSlot(this, SLOT(update()), "MRawImages");


	//*** WINDOW LAYOUT STUFF ***//
	QWidget* imageWidget = new QWidget(this);
    QTabWidget* imageTabs = new QTabWidget(imageWidget);
	QHBoxLayout* imageTabLayout = new QHBoxLayout(imageWidget);

    imageTabs->addTab(topImageViewer, tr("Top Image"));
    imageTabs->addTab(bottomImageViewer, tr("Bottom Image"));

    imageTabLayout->addWidget(imageTabs);
	imageWidget->setLayout(imageTabLayout);

    this->setCentralWidget(imageWidget);
	this->update();

}

void QtDemo::update()
{
    //no useless computation
    if (!this->isVisible())
        return;

    imageTranscribe->acquireNewImage();

    vision->notifyImage(sensors->getImage(Camera::TOP), sensors->getImage(Camera::BOTTOM));
    // Will need to get these to be diffent thresholded images but vision
    // appears to only threhold one at the moment!
    bottomRawImage->mutable_image()->assign(reinterpret_cast<const char *>
                                            (vision->thresh->thresholdedBottom),
                                            AVERAGED_IMAGE_SIZE);
    topRawImage->mutable_image()->assign(reinterpret_cast<const char *>
                                         (vision->thresh->thresholded),
                                         AVERAGED_IMAGE_SIZE);
    emit imagesUpdated();
}
}
}
