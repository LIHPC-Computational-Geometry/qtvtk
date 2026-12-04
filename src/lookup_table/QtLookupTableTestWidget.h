#ifndef QT_LOOKUP_TABLE_TEST_WIDGET_H
#define QT_LOOKUP_TABLE_TEST_WIDGET_H

#include "QtVtk/QtVtkGraphicWidget.h"

#include <QMainWindow>

#include <vtkLookupTable.h>
#include <vtkPolyDataMapper.h>
#include <vtkSmartPointer.h>


class QtLookupTableTestWidget : public QMainWindow
{
	Q_OBJECT

	public :
	
	QtLookupTableTestWidget ( );
	virtual ~QtLookupTableTestWidget ( )
	{ }


	private slots :
	
	void modifyLookupTableCallback ( );
	void colorTableModifiedCallback (const vtkLookupTable&);


	private :

	QtVtkGraphicWidget*					_graphicWidget;
	vtkSmartPointer<vtkPolyDataMapper>	_mapper;
};	// class QtLookupTableTestWidget



#endif	// #ifndef QT_LOOKUP_TABLE_TEST_WIDGET_H
