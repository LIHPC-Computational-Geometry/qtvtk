#include "QtVtk/QtVtkLookupTableWidget.h"
#include <QtUtil/QtMessageBox.h>
#include <QtUtil/QtUnicodeHelper.h>
#include <TkUtil/Exception.h>

#include <QFormLayout>
#include <QVBoxLayout>
#include <QImage>
#include <QPixmap>
#include <QSignalBlocker>

#include <vtkColorTransferFunction.h>

#include <algorithm>
#include <cmath>
#include <vector>

using namespace TkUtil;
using namespace std;

static const    Charset charset ("àéèùô");
USE_ENCODING_AUTODETECTION

// =================================================================================================================================
//                                        LA CLASSE QtVtkLookupTableWidget::VtkLookupTable
// =================================================================================================================================

const int		QtVtkLookupTableWidget::VtkLookupTable::paletteType		= 63;
const int		QtVtkLookupTableWidget::VtkLookupTable::inversion		= 64;
const string	QtVtkLookupTableWidget::VtkLookupTable::rainbowType ("rainbow");
const string	QtVtkLookupTableWidget::VtkLookupTable::coolToWarmType ("coolToWarm");
const string	QtVtkLookupTableWidget::VtkLookupTable::viridisType ("viridis");
const string	QtVtkLookupTableWidget::VtkLookupTable::plasmaType ("plasma");
const string	QtVtkLookupTableWidget::VtkLookupTable::grayScaleType ("grayScale");


vtkLookupTable* QtVtkLookupTableWidget::VtkLookupTable::create (const QtVtkLookupTableWidget::VtkLookupTable& lt)
{
	vtkLookupTable*	lookupTable	= vtkLookupTable::New ( );

	lt.applyPalette (*lookupTable);

	return lookupTable;
}	// VtkLookupTable::create


QtVtkLookupTableWidget::VtkLookupTable::Palette QtVtkLookupTableWidget::VtkLookupTable::stringToPalette (const string& name)
{
	if (name == QtVtkLookupTableWidget::VtkLookupTable::rainbowType)
		return QtVtkLookupTableWidget::VtkLookupTable::Rainbow;
	else if (name == QtVtkLookupTableWidget::VtkLookupTable::coolToWarmType)
		return QtVtkLookupTableWidget::VtkLookupTable::CoolToWarm;
	else if (name == QtVtkLookupTableWidget::VtkLookupTable::viridisType)
		return QtVtkLookupTableWidget::VtkLookupTable::Viridis;
	else if (name == QtVtkLookupTableWidget::VtkLookupTable::plasmaType)
		return QtVtkLookupTableWidget::VtkLookupTable::Plasma;
	else if (name == QtVtkLookupTableWidget::VtkLookupTable::grayScaleType)
		return QtVtkLookupTableWidget::VtkLookupTable::Grayscale;

	throw Exception (UTF8String (string ("Palette inconnue :") + name));
}	// VtkLookupTable::stringToPalette


string QtVtkLookupTableWidget::VtkLookupTable::paletteToString (QtVtkLookupTableWidget::VtkLookupTable::Palette palette)
{
	switch (palette)
	{
		case QtVtkLookupTableWidget::VtkLookupTable::Rainbow		:
			return QtVtkLookupTableWidget::VtkLookupTable::rainbowType;
		case QtVtkLookupTableWidget::VtkLookupTable::CoolToWarm		:
			return QtVtkLookupTableWidget::VtkLookupTable::coolToWarmType;
		case QtVtkLookupTableWidget::VtkLookupTable::Viridis	:
			return QtVtkLookupTableWidget::VtkLookupTable::viridisType;
		case QtVtkLookupTableWidget::VtkLookupTable::Plasma			:
			return QtVtkLookupTableWidget::VtkLookupTable::plasmaType;
		case QtVtkLookupTableWidget::VtkLookupTable::Grayscale		:
			return QtVtkLookupTableWidget::VtkLookupTable::grayScaleType;
	}	// switch (palette)

	throw Exception (UTF8String ("Palette inconnue"));
}	// VtkLookupTable::paletteToString


QtVtkLookupTableWidget::VtkLookupTable::VtkLookupTable (Palette p)
	: palette (p), rampType (VTK_RAMP_LINEAR), scaleType (VTK_SCALE_LINEAR),
	  tableMinRange (-1.E9), tableMaxRange (1E9), numColors (256), inverted (false)
{
}	// VtkLookupTable::VtkLookupTable


QtVtkLookupTableWidget::VtkLookupTable::VtkLookupTable (const QtVtkLookupTableWidget::VtkLookupTable& lt)
	: palette (lt.palette), rampType (lt.rampType), scaleType (lt.scaleType),
	  tableMinRange (lt.tableMinRange), tableMaxRange (lt.tableMaxRange), numColors (lt.numColors), inverted (lt.inverted)
{
}	// VtkLookupTable::VtkLookupTable


QtVtkLookupTableWidget::VtkLookupTable& QtVtkLookupTableWidget::VtkLookupTable::operator = (const QtVtkLookupTableWidget::VtkLookupTable& lt)
{
	if (&lt != this)
	{
		palette			= lt.palette;
		rampType		= lt.rampType;
		scaleType		= lt.scaleType;
		tableMinRange	= lt.tableMinRange;
		tableMaxRange	= lt.tableMaxRange;
		numColors		= lt.numColors;
		inverted		= lt.inverted;
	}	// if (&lt != this)

	return *this;
}	// VtkLookupTable::operator =


void QtVtkLookupTableWidget::VtkLookupTable::applyPalette (vtkLookupTable& lookupTable) const
{
	lookupTable.SetNumberOfTableValues (numColors);
	lookupTable.SetAnnotation (vtkVariant (inversion), true == inverted ? vtkStdString ("1") : vtkStdString (""));

    // Réinitialisation des plages HSV par défaut
    double	hueRange [2]		= { 0.0, 0.667 };	// Teinte
    double	saturationRange [2]	= { 1.0, 1.0 };		// Saturation
    double	valueRange [2]		= { 1.0, 1.0 };		// Luminosité
    double	alphaRange [2]		= { 1.0, 1.0 };
	lookupTable.SetHueRange (hueRange [0], hueRange [1]);
	lookupTable.SetSaturationRange (saturationRange [0], saturationRange [1]);
	lookupTable.SetValueRange (valueRange [0], valueRange [1]);
	lookupTable.SetAlphaRange (alphaRange [0], alphaRange [1]);
	
    // Cas 1 : Palettes natives HSV de vtkLookupTable
    if ((QtVtkLookupTableWidget::VtkLookupTable::Rainbow == palette) || (QtVtkLookupTableWidget::VtkLookupTable::Grayscale == palette))
    {
		if (palette == QtVtkLookupTableWidget::VtkLookupTable::Rainbow)
        {
            lookupTable.SetHueRange (true == inverted ? hueRange [1] : hueRange [0], true == inverted ? hueRange [0] : hueRange [1]);
            lookupTable.SetAnnotation (vtkVariant (paletteType), vtkStdString (rainbowType));
        }
        else if (palette == QtVtkLookupTableWidget::VtkLookupTable::Grayscale)
        {
            lookupTable.SetHueRange (0.0, 0.0);
            lookupTable.SetSaturationRange (0.0, 0.0);
			lookupTable.SetValueRange (true == inverted ? 1. : 0., true == inverted ? 0. : 1.);
            lookupTable.SetAnnotation (vtkVariant (paletteType), vtkStdString (grayScaleType));
        }

        lookupTable.ForceBuild ( );
        
        return;
    }	// if ((QtVtkLookupTableWidget::VtkLookupTable::Rainbow == palette) || (QtVtkLookupTableWidget::VtkLookupTable::Grayscale == palette))

    // Cas 2 : Palettes scientifiques via vtkColorTransferFunction échantillonnées dans la LUT
    auto ctf = vtkSmartPointer<vtkColorTransferFunction>::New ( );

    struct ControlPoint { double pos, r, g, b; };
    std::vector<ControlPoint> points;

    if (QtVtkLookupTableWidget::VtkLookupTable::CoolToWarm == palette) 
    {
        ctf->SetColorSpaceToDiverging ( );
        points = {
            {0.0, 0.230, 0.299, 0.754},
            {0.5, 0.865, 0.865, 0.865},
            {1.0, 0.706, 0.016, 0.150}
        };
        lookupTable.SetAnnotation (vtkVariant (paletteType), vtkStdString (coolToWarmType));
    }	// if (QtVtkLookupTableWidget::VtkLookupTable::CoolToWarm == palette)
    else if (QtVtkLookupTableWidget::VtkLookupTable::Viridis == palette) 
    {
        ctf->SetColorSpaceToRGB ( );
        points = {
            {0.00, 0.267, 0.005, 0.329},
            {0.25, 0.229, 0.322, 0.545},
            {0.50, 0.128, 0.567, 0.551},
            {0.75, 0.369, 0.789, 0.383},
            {1.00, 0.993, 0.906, 0.144}
        };
        lookupTable.SetAnnotation (vtkVariant (paletteType), vtkStdString (viridisType));
    }	// if (QtVtkLookupTableWidget::VtkLookupTable::Viridis == palette)
    else if (QtVtkLookupTableWidget::VtkLookupTable::Plasma == palette)
    {
        ctf->SetColorSpaceToRGB ( );
        points = {
            {0.00, 0.050, 0.030, 0.528},
            {0.25, 0.494, 0.012, 0.658},
            {0.50, 0.798, 0.280, 0.470},
            {0.75, 0.973, 0.580, 0.254},
            {1.00, 0.940, 0.975, 0.131}
        };
        lookupTable.SetAnnotation (vtkVariant (paletteType), vtkStdString (plasmaType));
    }	// if (QtVtkLookupTableWidget::VtkLookupTable::Plasma == palette)

    for (const auto& pt : points) 
    {
        double pos = true == inverted ? (1.0 - pt.pos) : pt.pos;
        ctf->AddRGBPoint (pos, pt.r, pt.g, pt.b);
    }

    // Échantillonnage de la fonction de transfert en respectant la forme (Ramp)
    for (int i = 0; i < numColors; ++i) 
    {
        double t = static_cast<double>(i) / (numColors - 1);

        if (VTK_RAMP_SQRT == rampType)
            t = std::sqrt (t);
        else if (VTK_RAMP_SCURVE == rampType)
            t = 0.5 * (1.0 - std::cos(t * 3.14159265358979323846));

        double rgb[3]	= { 0., 0., 0. };
        ctf->GetColor (t, rgb);
        lookupTable.SetTableValue (i, rgb [0], rgb [1], rgb [2], 1.0);
    }	// for (int i = 0; i < numColors; ++i)
}	// QtVtkLookupTableWidget::VtkLookupTable::applyPalette


// =================================================================================================================================
//                                                 LA CLASSE QtVtkLookupTableWidget
// =================================================================================================================================

QtVtkLookupTableWidget::QtVtkLookupTableWidget (QWidget* parent)
    : QWidget (parent), _lookupTable (vtkSmartPointer<vtkLookupTable>::New ( ))
{
    createGui ( );
//    parametersChangedCallback ( );	// Ne pas actualiser le widget dans le constructeur
}	// QtVtkLookupTableWidget::QtVtkLookupTableWidget


void QtVtkLookupTableWidget::createGui ( )
{
    auto* mainLayout = new QVBoxLayout (this);
    auto* formLayout = new QFormLayout ( );

    // 1. Fonction de transfert (Palette)
    _paletteComboBox = new QComboBox (this);
    _paletteComboBox->addItem ("Arc-en-ciel", static_cast<int>(QtVtkLookupTableWidget::VtkLookupTable::Rainbow));
    _paletteComboBox->addItem ("Cool to Warm (Divergente)", static_cast<int>(QtVtkLookupTableWidget::VtkLookupTable::CoolToWarm));
    _paletteComboBox->addItem ("Viridis (Scientifique)", static_cast<int>(QtVtkLookupTableWidget::VtkLookupTable::Viridis));
    _paletteComboBox->addItem ("Plasma (Thermique)", static_cast<int>(QtVtkLookupTableWidget::VtkLookupTable::Plasma));
    _paletteComboBox->addItem ("Niveaux de gris", static_cast<int>(QtVtkLookupTableWidget::VtkLookupTable::Grayscale));

    // 2. Nombre de couleurs
    _numColorsSpinBox = new QSpinBox (this);
    _numColorsSpinBox->setRange (2, 4096);
    _numColorsSpinBox->setValue (256);

    // 3. Forme de la rampe (Ramp)
    _rampComboBox = new QComboBox (this);
    _rampComboBox->addItem ("Linéaire (Linear)", VTK_RAMP_LINEAR);
    _rampComboBox->addItem ("Courbe en S (S-Curve)", VTK_RAMP_SCURVE);
    _rampComboBox->addItem ("Carrée (Sqrt)", VTK_RAMP_SQRT);
    _rampComboBox->setCurrentIndex(1); // S-Curve est le défaut historique de VTK

    // 4. Échelle (Normale vs Log10)
    _scaleComboBox = new QComboBox (this);
    _scaleComboBox->addItem ("Normale (Linéaire)", VTK_SCALE_LINEAR);
    _scaleComboBox->addItem ("Logarithmique (Log10)", VTK_SCALE_LOG10);

    // 5. Domaine (Range Min / Max)
    _minSpinBox = new QDoubleSpinBox (this);
    _minSpinBox->setRange (-1e9, 1e9);
    _minSpinBox->setDecimals (4);
    _minSpinBox->setValue (0.0);

    _maxSpinBox = new QDoubleSpinBox (this);
    _maxSpinBox->setRange (-1e9, 1e9);
    _maxSpinBox->setDecimals (4);
    _maxSpinBox->setValue (1.0);

    // 6. Inversion de la palette
    _invertCheckBox = new QCheckBox("Inverser les couleurs", this);

    formLayout->addRow ("Fonction de transfert :", _paletteComboBox);
    formLayout->addRow ("Nombre de couleurs :", _numColorsSpinBox);
    formLayout->addRow ("Forme (Ramp) :", _rampComboBox);
    formLayout->addRow ("Échelle :", _scaleComboBox);
    formLayout->addRow ("Domaine Min :", _minSpinBox);
    formLayout->addRow ("Domaine Max :", _maxSpinBox);
    formLayout->addRow ("", _invertCheckBox);

    // 7. Aperçu visuel de la barre de couleurs
    _previewLabel = new QLabel (this);
    _previewLabel->setFixedHeight (24);
    _previewLabel->setFixedWidth (500);
    _previewLabel->setFrameStyle (QFrame::Panel | QFrame::Sunken);
    _previewLabel->setSizePolicy (QSizePolicy::Fixed, QSizePolicy::Fixed);

    mainLayout->addLayout (formLayout);
    mainLayout->addWidget (_previewLabel);

    // Connexions des signaux
    connect (_paletteComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_numColorsSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_rampComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_scaleComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_minSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_maxSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &QtVtkLookupTableWidget::parametersChangedCallback);
    connect (_invertCheckBox, &QCheckBox::toggled, this, &QtVtkLookupTableWidget::parametersChangedCallback);
}	// QtVtkLookupTableWidget::createGui


vtkSmartPointer<vtkLookupTable> QtVtkLookupTableWidget::getLookupTable ( ) const
{
    return _lookupTable;
}	// QtVtkLookupTableWidget::getLookupTable


void QtVtkLookupTableWidget::setLookupTable (vtkSmartPointer<vtkLookupTable> lookupTable)
{
	assert (0 != _numColorsSpinBox);
	assert (0 != _rampComboBox);
	assert (0 != _scaleComboBox);
	assert (0 != _minSpinBox);
	assert (0 != _maxSpinBox);
	assert (0 != _paletteComboBox);
	assert (0 != _invertCheckBox);

	try
	{
		if (!lookupTable)
			return;

		_lookupTable->DeepCopy (lookupTable);

		const QSignalBlocker b0 (_paletteComboBox);
		const QSignalBlocker b1 (_numColorsSpinBox);
		const QSignalBlocker b2 (_rampComboBox);
		const QSignalBlocker b3 (_scaleComboBox);
		const QSignalBlocker b4 (_minSpinBox);
		const QSignalBlocker b5 (_maxSpinBox);
		const QSignalBlocker b6 (_invertCheckBox);

		// Rem : en VTK >= 9 il sera preferable d'utiliser lut->GetInformation()->Set(A_KEY, "TableDeCouleursTemperature")
		// et if (lut->GetInformation()->Has(MON_NOM_KEY)) keyname = lut->GetInformation()->Get(A_KEY);
		vtkIdType	idx	= lookupTable->GetAnnotatedValueIndex (QtVtkLookupTableWidget::VtkLookupTable::paletteType);
		if (-1 != idx)
		{
			vtkStdString	type	= lookupTable->GetAnnotation (idx);
			if (false == type.empty ( ))
			{
				if (type == QtVtkLookupTableWidget::VtkLookupTable::rainbowType)
					_paletteComboBox->setCurrentIndex (0);
				else if (type == QtVtkLookupTableWidget::VtkLookupTable::coolToWarmType)
					_paletteComboBox->setCurrentIndex (1);
				else if (type == QtVtkLookupTableWidget::VtkLookupTable::viridisType)
					_paletteComboBox->setCurrentIndex (2);
				else if (type == QtVtkLookupTableWidget::VtkLookupTable::plasmaType)
					_paletteComboBox->setCurrentIndex (3);
				else if (type == QtVtkLookupTableWidget::VtkLookupTable::grayScaleType)
					_paletteComboBox->setCurrentIndex (4);
			}	// if (false == type.empty ( ))
		}	// if (-1 != idx)
		idx	= lookupTable->GetAnnotatedValueIndex (QtVtkLookupTableWidget::VtkLookupTable::inversion);
		if (-1 != idx)
		{
			vtkStdString	inversion	= lookupTable->GetAnnotation (idx);
			_invertCheckBox->setChecked (!inversion.empty ( ));
		}	// if (-1 != idx)
		_numColorsSpinBox->setValue (_lookupTable->GetNumberOfTableValues ( ));
		_rampComboBox->setCurrentIndex (_rampComboBox->findData (_lookupTable->GetRamp ( )));
		_scaleComboBox->setCurrentIndex (_scaleComboBox->findData (_lookupTable->GetScale ( )));
		double range [2]	= { 0., 0. };
		_lookupTable->GetTableRange (range);
		_minSpinBox->setValue (range[0]);
		_maxSpinBox->setValue (range[1]);

		updatePreview ( );
	}
	catch (const Exception& exc)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << exc.getFullMessage ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (const exception& e)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << e.what ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (...)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : erreur non documentée."; 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
}	// QtVtkLookupTableWidget::setLookupTable


void QtVtkLookupTableWidget::resizeEvent (QResizeEvent* event)
{
	assert (0 != _previewLabel);
	
    QWidget::resizeEvent (event);
    if (true == isVisible ( ))
    {
		// Attention : le widget à une facheuse tendance à s´étirer pixel par pixel ...
		int	w	= contentsRect ( ).width ( ) - 2 * (layout ( )->contentsMargins ( ).right ( ) + layout ( )->contentsMargins ( ).left ( ) + layout ( )->spacing ( ));
		_previewLabel->setFixedWidth (w);
	}	// if (true == isVisible ( ))

    updatePreview ( );
}	// QtVtkLookupTableWidget::resizeEvent


void QtVtkLookupTableWidget::parametersChangedCallback ( )
{
	assert (0 != _numColorsSpinBox);
	assert (0 != _rampComboBox);
	assert (0 != _scaleComboBox);
	assert (0 != _minSpinBox);
	assert (0 != _maxSpinBox);
	assert (0 != _paletteComboBox);
	assert (0 != _invertCheckBox);
	
	try
	{
		if (!_lookupTable)
			return;

		int		numColors	= _numColorsSpinBox->value ( );
		int		ramp		= _rampComboBox->currentData ( ).toInt ( );
		int		scale		= _scaleComboBox->currentData ( ).toInt ( );
		double	minVal		= _minSpinBox->value ( );
		double	maxVal		= _maxSpinBox->value ( );
		auto	palette		= static_cast<QtVtkLookupTableWidget::VtkLookupTable::Palette>(_paletteComboBox->currentData ( ).toInt ( ));
		bool	invert		= _invertCheckBox->isChecked ( );

		// Sécurité : VTK interdit les bornes <= 0 en échelle logarithmique
		if (scale == VTK_SCALE_LOG10) 
		{
			if (minVal <= 0.0)
			{
				minVal = 1e-6;
				const QSignalBlocker blocker (_minSpinBox);
				_minSpinBox->setValue (minVal);
			}	// if (minVal <= 0.0)
			if (maxVal <= minVal)
			{
				maxVal = minVal * 10.0;
				const QSignalBlocker blocker (_maxSpinBox);
				_maxSpinBox->setValue (maxVal);
			}	// if (maxVal <= minVal)
		}	// if (scale == VTK_SCALE_LOG10)

		_lookupTable->SetNumberOfTableValues (numColors);
		_lookupTable->SetRamp (ramp);
		_lookupTable->SetScale (scale);
		_lookupTable->SetTableRange (minVal, maxVal);

		QtVtkLookupTableWidget::VtkLookupTable	lt (palette);
		lt.rampType			= ramp;
		lt.numColors		= numColors;
		lt.scaleType		= scale;
		lt.tableMinRange	= minVal;
		lt.tableMaxRange	= maxVal;
		lt.inverted			= invert;
		lt.applyPalette (*_lookupTable);

		updatePreview ( );

		emit lookupTableChanged (*_lookupTable);
	}
	catch (const Exception& exc)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << exc.getFullMessage ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (const exception& e)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << e.what ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (...)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : erreur non documentée."; 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
}	// QtVtkLookupTableWidget::parametersChangedCallback


void QtVtkLookupTableWidget::updatePreview ( )
{
	try
	{
		if (0 == _lookupTable || 0 == _previewLabel)
			return;

		int		width = std::max (100, _previewLabel->width ( ));
		QImage	image (width, 1, QImage::Format_RGB32);

		double range[2] = {  0., 0. };
		_lookupTable->GetTableRange (range);

		for (int x = 0; x < width; ++x)
		{
			double ratio	= static_cast<double>(x) / (width - 1);
			double val		= range [0] + ratio * (range [1] - range [0]);

			// MapValue retourne un pointeur vers 4 unsigned char [R, G, B, A]
			const unsigned char* rgba = _lookupTable->MapValue (val);
			image.setPixel (x, 0, qRgb(rgba [0], rgba [1], rgba [2]));
		}	// for (int x = 0; x < width; ++x)

		_previewLabel->setPixmap (QPixmap::fromImage (image.scaled (_previewLabel->size ( ), Qt::IgnoreAspectRatio, Qt::FastTransformation)));
	}
	catch (const Exception& exc)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << exc.getFullMessage ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (const exception& e)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : " << e.what ( ); 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
	catch (...)
	{
		UTF8String      message (charset);                         
		message << "Impossibilité d'actualiser la palette de couleur : erreur non documentée."; 
		QtMessageBox::displayErrorMessage (this, "Actualisation de la palette de couleur", message);
	}
}	// QtVtkLookupTableWidget::updatePreview
