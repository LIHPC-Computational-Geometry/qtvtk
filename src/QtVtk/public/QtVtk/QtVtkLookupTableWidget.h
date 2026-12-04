/**
 * \file                QtVtkLookupTableWidget.h
 * \author              Charles PIGNEROL, CEA/DAM/DCLC
 * \date                04/12/2026
 */
#ifndef QT_VTK_LOOKUP_WIDGET_H
#define QT_VTK_LOOKUP_WIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QResizeEvent>

#include <vtkSmartPointer.h>
#include <vtkLookupTable.h>

/**
 * Classe de panneau Qt permettant de paramétrer/instancier une vtkLookupTable.
 * La vtkLookupTable doit toujours être paramétrée via ce widget afin de
 * maintenir l'ensemble en cohérence. A ce titre la vtkLookupTable doit être instanciée
 * via QtVtkLookupTableWidget::VtkLookupTable::create (QtVtkLookupTableWidget::VtkLookupTable ( ));
 */
class QtVtkLookupTableWidget : public QWidget 
{
    Q_OBJECT

	public :

	struct VtkLookupTable
	{
		static vtkLookupTable* create (const VtkLookupTable&);

		/**
		* Les différentes palettes de couleur proposées.
		*/
		enum Palette {
			Rainbow,		// Arc-en-ciel classique bleu -> rouge
			CoolToWarm,
			Viridis,		// standard scientifique, perceptuellement uniforme
			Plasma,			// thermique, haute dynamique
			Grayscale,		// médical, densité
			LastPalette = Grayscale
			};	// enum Palette

		static Palette stringToPalette (const std::string& name);
		static std::string paletteToString (Palette p);

		static const std::string	rainbowType;
		static const std::string	coolToWarmType;
		static const std::string	viridisType;
		static const std::string	plasmaType;
		static const std::string	grayScaleType;

		static const int	paletteType, inversion;

		VtkLookupTable (Palette p = Rainbow);
		VtkLookupTable (const VtkLookupTable&);
		VtkLookupTable& operator = (const VtkLookupTable&);
		void applyPalette (vtkLookupTable&) const;

		Palette	palette;
		int		rampType;						// VTK_RAMP_LINEAR, VTK_RAMP_SCURVE, VTK_RAMP_SQRT
		int		scaleType;						// VTK_SCALE_LINEAR, VTK_SCALE_LOG10
		double	tableMinRange, tableMaxRange;	// domaine des données physiques analysées
		int		numColors;
		bool	inverted;
	};	// struct VtkLookupTable

	/**
	 * Constructeur. RAS.
	 */
    explicit QtVtkLookupTableWidget (QWidget* parent = nullptr);	

    /**
     * @return	Retourne l'instance t.q. paramétrée.
     */
    virtual vtkSmartPointer<vtkLookupTable> getLookupTable ( ) const;

    /**
     * @param	Nouvelle table de couleur à prendre en compte poour paramétrage.
     */
    virtual void setLookupTable (vtkSmartPointer<vtkLookupTable> lookupTable);


	signals :

    /**
     * Émis à chaque modification de la table de couleur.
	 */
    void lookupTableChanged (const vtkLookupTable&);


	protected :

    virtual void createGui ( );
    virtual void resizeEvent (QResizeEvent* event) override;
    virtual void updatePreview ( );


	private slots :

    virtual void parametersChangedCallback ( );


	private :

    vtkSmartPointer<vtkLookupTable>	_lookupTable;

    QComboBox*						_paletteComboBox	= nullptr;
    QSpinBox*						_numColorsSpinBox	= nullptr;
    QComboBox*						_rampComboBox		= nullptr;
    QComboBox*						_scaleComboBox		= nullptr;
    QDoubleSpinBox*					_minSpinBox			= nullptr;
    QDoubleSpinBox*					_maxSpinBox			= nullptr;
    QCheckBox*						_invertCheckBox		= nullptr;
    QLabel*							_previewLabel		= nullptr;
};	// class QtVtkLookupTableWidget

#endif	// QT_VTK_LOOKUP_WIDGET_H
