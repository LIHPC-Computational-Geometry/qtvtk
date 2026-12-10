/**
 * \file                QtVtkLookupTableDialog.h
 * \author              Charles PIGNEROL, CEA/DAM/DCLC
 * \date                04/12/2026
 */
#ifndef QT_VTK_LOOKUP_DIALOG_H
#define QT_VTK_LOOKUP_DIALOG_H

#include "QtVtk/QtVtkLookupTableWidget.h"

#include <QDialog>


/**
 * Classe de boite de dialogue Qt permettant de paramétrer/instancier une vtkLookupTable.
 * La vtkLookupTable doit toujours être paramétrée via cette boite de dialogue afin de
 * maintenir l'ensemble en cohérence. A ce titre la vtkLookupTable doit être instanciée
 * via QtVtkLookupTableWidget::VtkLookupTable::create (QtVtkLookupTableWidget::VtkLookupTable ( ));
 */
class QtVtkLookupTableDialog : public QDialog 
{
    Q_OBJECT

	public :

	/**
	 * Constructeur. RAS.
	 */
    explicit QtVtkLookupTableDialog (QWidget* parent = nullptr, bool modal = false);	

    /**
     * @return	Retourne l'instance t.q. paramétrée.
     */
    virtual vtkSmartPointer<vtkLookupTable> getLookupTable ( ) const;

    /**
     * @param	Nouvelle table de couleur à prendre en compte poour paramétrage.
     */
    virtual void setLookupTable (vtkSmartPointer<vtkLookupTable> lookupTable);

	/**
	 * @return	Le panneau de paramétrage de la table de couleur.
	 */
	virtual QtVtkLookupTableWidget& getLookupTableWidget ( );
	virtual const QtVtkLookupTableWidget& getLookupTableWidget ( ) const;


	signals :

    /**
     * Émis lorsque l'utilisateur clique sur "Appliquer".
	 */
    void lookupTableModified (vtkLookupTable&);

    /**
     * Émis lorsque l'utilisateur clique sur "Fermer".
	 */
    void closed (QtVtkLookupTableDialog*);


	protected :

    virtual void createGui ( );

	/**
	 * Envoit le signal "closed" avec en argument cette instance.
	 */
	virtual void accept ( );


	private slots :

	/**
	 * Envoit le signal lookupTableModified lorsque l'utilisateur clique sur le bouton Appliquer
	 */
    virtual void applyCallback ( );

	/**
	 * Envoit le signal "closed" avec en argument cette instance.
	 */
	virtual void closeEvent (QCloseEvent* event);


	private :

    QtVtkLookupTableWidget*			_lookupTableWidget = nullptr;
};	// class QtVtkLookupTableDialog

#endif	// QT_VTK_LOOKUP_DIALOG_H
