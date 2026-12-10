#include "QtVtk/QtVtkLookupTableDialog.h"
#include <QtUtil/QtConfiguration.h>
#include <QtUtil/QtDlgClosurePanel.h>

#include <QFrame>
#include <QVBoxLayout>

#include <assert.h>


QtVtkLookupTableDialog::QtVtkLookupTableDialog (QWidget* parent, bool modal)
    : QDialog (parent, true == modal ? (Qt::WindowFlags)(QtConfiguration::modalDialogWFlags | Qt::WindowStaysOnTopHint) : (Qt::WindowFlags)(QtConfiguration::amodalDialogWFlags | Qt::WindowStaysOnTopHint)),
    _lookupTableWidget (0)
{
    createGui ( );
}	// QtVtkLookupTableDialog::QtVtkLookupTableDialog


void QtVtkLookupTableDialog::createGui ( )
{
    auto* mainLayout	= new QVBoxLayout (this);
	_lookupTableWidget	= new QtVtkLookupTableWidget (this);
	mainLayout->addWidget (_lookupTableWidget);

	QFrame*	separator	= new QFrame (this);
	separator->setFrameStyle (QFrame::HLine | QFrame::Sunken);
	separator->setMidLineWidth (2);
	mainLayout->addWidget (separator);

	QtDlgClosurePanel*	closurePanel	= new QtDlgClosurePanel (this, false, "Appliquer", "", "Fermer");
	closurePanel->getApplyButton ( )->setAutoDefault (false);
	closurePanel->getApplyButton ( )->setDefault (false);
	connect (closurePanel->getApplyButton ( ), SIGNAL(clicked ( )), this, SLOT (applyCallback ( )));
	closurePanel->getCancelButton ( )->setAutoDefault (false);
	closurePanel->getCancelButton ( )->setDefault (false);
	connect (closurePanel->getCancelButton ( ), SIGNAL(clicked ( )), this, SLOT (accept ( )));
	mainLayout->addWidget (closurePanel);
	
	adjustSize ( );
}	// QtVtkLookupTableDialog::createGui


vtkSmartPointer<vtkLookupTable> QtVtkLookupTableDialog::getLookupTable ( ) const
{
	assert (0 != _lookupTableWidget);
    return _lookupTableWidget->getLookupTable ( );
}	// QtVtkLookupTableDialog::getLookupTable


void QtVtkLookupTableDialog::setLookupTable (vtkSmartPointer<vtkLookupTable> lookupTable)
{
	assert (0 != _lookupTableWidget);
	_lookupTableWidget->setLookupTable (lookupTable);
}	// QtVtkLookupTableDialog::setLookupTable


QtVtkLookupTableWidget& QtVtkLookupTableDialog::getLookupTableWidget ( )
{
	assert (0 != _lookupTableWidget);
	return *_lookupTableWidget;
}	// QtVtkLookupTableDialog::getLookupTableWidget


const QtVtkLookupTableWidget& QtVtkLookupTableDialog::getLookupTableWidget ( ) const
{
	assert (0 != _lookupTableWidget);
	return *_lookupTableWidget;
}	// QtVtkLookupTableDialog::getLookupTableWidget
	
	
void QtVtkLookupTableDialog::applyCallback ( )
{
    emit lookupTableModified (*getLookupTable ( ));
}	// QtVtkLookupTableDialog::applyCallback


void QtVtkLookupTableDialog::accept ( )
{
	QDialog::accept ( );
    emit closed (this);
}	// QtVtkLookupTableDialog::accept


void QtVtkLookupTableDialog::closeEvent (QCloseEvent* event)
{
	event->accept ( );
    emit closed (this);
}	// QtVtkLookupTableDialog::closeEvent
