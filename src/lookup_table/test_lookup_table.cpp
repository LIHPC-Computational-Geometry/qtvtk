#include "QtLookupTableTestWidget.h"

#include <QApplication>
#include <QSurfaceFormat>

#include <iostream>
using namespace std;


int main (int argc, char* argv[])
{
    // Requis avant QApplication pour initialiser correctement le contexte OpenGL de VTK
#if (VTK_MAJOR_VERSION >= 9)
	QSurfaceFormat fmt;
	fmt.setRenderableType (QSurfaceFormat::OpenGL);
	fmt.setVersion (3, 2);
	fmt.setProfile (QSurfaceFormat::CoreProfile);
	fmt.setSwapBehavior (QSurfaceFormat::DoubleBuffer);
	fmt.setRedBufferSize (8);
	fmt.setGreenBufferSize (8);
	fmt.setBlueBufferSize (8);
	fmt.setDepthBufferSize (24);
	fmt.setStencilBufferSize (8);
	fmt.setAlphaBufferSize (0);
	fmt.setStereo (false);
	fmt.setSamples (0);//vtkOpenGLRenderWindow::GetGlobalMaximumNumberOfMultiSamples( ));
	QSurfaceFormat::setDefaultFormat (fmt);
#endif  // #if (VTK_MAJOR_VERSION >= 9)

    QApplication app (argc, argv);

    QtLookupTableTestWidget	mainWindow;
    mainWindow.setWindowTitle ("Démo VtkLookupTableWidget");
    mainWindow.resize (1000, 600);

    mainWindow.show( );

    return app.exec( );
}
