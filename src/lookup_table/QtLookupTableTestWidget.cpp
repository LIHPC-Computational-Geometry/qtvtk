#include "QtLookupTableTestWidget.h"

#include <QVBoxLayout>
#include <QPushButton>

#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>
#include <vtkElevationFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkScalarBarActor.h>
#include <vtkScalarBarWidget.h>
#include <vtkTextProperty.h>

#include "QtVtk/QtVtkLookupTableDialog.h"

#include <iostream>
using namespace std;


QtLookupTableTestWidget::QtLookupTableTestWidget ( )
	: QMainWindow ( ), _graphicWidget (0), _mapper (0)
{
    setWindowTitle ("Démo VtkLookupTableWidget");
    resize (1000, 600);

    auto*	centralWidget	= new QWidget (this);
    auto*	mainLayout		= new QVBoxLayout (centralWidget);

    // 1. Création du widget de rendu 3D VTK
    _graphicWidget	= new QtVtkGraphicWidget (centralWidget);
    auto	renderWindow	= _graphicWidget->getRenderWindow ( );
    auto	renderer		= vtkSmartPointer<vtkRenderer>::New ( );
    renderer->SetBackground (0.15, 0.17, 0.20);
    renderWindow->AddRenderer (renderer);

    // 2. Création d'une géométrie de test avec des données scalaires (Sphère + Altitude)
	auto	sphere			= vtkSmartPointer<vtkSphereSource>::New ( );
    sphere->SetThetaResolution (48);
    sphere->SetPhiResolution (48);

    auto	elevation		= vtkSmartPointer<vtkElevationFilter>::New ( );
    elevation->SetInputConnection (sphere->GetOutputPort ( ));
    elevation->SetLowPoint (0.0, -0.5, 0.0);
    elevation->SetHighPoint (0.0, 0.5, 0.0);
    elevation->SetScalarRange (0.0, 1.0);

    // 3. Connexion du Mapper à la LookupTable générée par le widget
	auto	lookupTable		= QtVtkLookupTableWidget::VtkLookupTable::create (QtVtkLookupTableWidget::VtkLookupTable ( ));
    _mapper					= vtkSmartPointer<vtkPolyDataMapper>::New ( );
    _mapper->SetInputConnection (elevation->GetOutputPort ( ));
    _mapper->SetLookupTable (lookupTable);
    _mapper->SetScalarRange (lookupTable->GetTableRange ( ));
    _mapper->SetUseLookupTableScalarRange (true);
    auto	actor			= vtkSmartPointer<vtkActor>::New ( );
    actor->SetMapper (_mapper);
    renderer->AddActor (actor);

    // 4. Ajout d'une barre de légende (ScalarBar) liée à la même LookupTable
    auto	scalarBar		= vtkSmartPointer<vtkScalarBarActor>::New ( );
    scalarBar->SetLookupTable (lookupTable);
    scalarBar->SetTitle ("Altitude");
    scalarBar->SetNumberOfLabels (5);
    scalarBar->GetTitleTextProperty ( )->SetFontSize (14);
    scalarBar->GetLabelTextProperty ( )->SetFontSize (12);
	// vtkScalarBarWidget : pas dans un smart pointer d'une fonction locale ...
	vtkScalarBarWidget*	scalarBarWidget = vtkScalarBarWidget::New ( );
	scalarBarWidget->SetInteractor (renderWindow->GetInteractor ( ));
	scalarBarWidget->SetScalarBarActor (scalarBar);
	scalarBarWidget->On ( );
		
	// 5. Paramétrage de la table de couleur :
	QPushButton*	lookupTableButton	= new QPushButton ("Table de couleurs ...", centralWidget);
	connect (lookupTableButton, SIGNAL (clicked ( )), this, SLOT (modifyLookupTableCallback ( )));

    // 6. Assemblage de la fenêtre principale
    mainLayout->addWidget (_graphicWidget, 1); // Le widget 3D prend tout l'espace restant
    mainLayout->addWidget (lookupTableButton);

    setCentralWidget (centralWidget);
}	// QtLookupTableTestWidget::QtLookupTableTestWidget


void QtLookupTableTestWidget::modifyLookupTableCallback ( )
{
	auto*	lookupTableDialog	= new QtVtkLookupTableDialog (this, false);
	lookupTableDialog->setLookupTable (vtkLookupTable::SafeDownCast (_mapper->GetLookupTable ( )));
	connect (lookupTableDialog, SIGNAL (lookupTableModified (const vtkLookupTable&)), this, SLOT (colorTableModifiedCallback (const vtkLookupTable&)));
	lookupTableDialog->show ( );
}	// QtLookupTableTestWidget::modifyLookupTableCallback


void QtLookupTableTestWidget::colorTableModifiedCallback (const vtkLookupTable& lookupTable)
{
	cout << "QtLookupTableTestWidget::colorTableModifiedCallback CALLED" << endl;
	vtkLookupTable*	mapperLookupTable	= vtkLookupTable::SafeDownCast (_mapper->GetLookupTable ( ));
	mapperLookupTable->DeepCopy ((vtkScalarsToColors*)&lookupTable);
mapperLookupTable->PrintSelf (cout, *vtkIndent::New ( ));
	_graphicWidget->GetRenderWindow ( )->Render ( );
}	// QtLookupTableTestWidget::colorTableModifiedCallback


