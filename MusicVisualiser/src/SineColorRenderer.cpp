//
//  SineColorRenderer.cpp
//  MusicVisualiser
//
//  Created by Johanna Sacher on 20.11.26.
//
#include "SineColorRenderer.h"

SineColorRenderer::SineColorRenderer(){}

void SineColorRenderer::setup(std::string name, float &mainGuiHeight)
{
	lerpDefault = false;
	numberOfRibbonsDefault = 3;
	distanceDefault = 150;
	amplitudeDefault = 80;
	indexShiftDefault = 6;
	colorModifierDefault = 0.001;
	
	SineRibbonsVisualization::setup(name, mainGuiHeight);
	
	parameters.add(redModifier.set("Red Modifier", 1, 0.001, 2));
	parameters.add(blueModifier.set("Blue Modifier", 1, 0.001, 2));
	parameters.add(greenModifier.set("Green Modifier", 1, 0.001, 2));
	
}

void SineColorRenderer::Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle)
{
	ofSetColor(127 + 127 * sin(bandCounter * (spectrumValue * redModifier + colorModifier + 0.01) + time),
			   127 + 127 * sin(bandCounter * (spectrumValue * blueModifier + colorModifier + 0.011) + time),
			   127 + 127 * sin(bandCounter * (spectrumValue * greenModifier + colorModifier + 0.012) + time));
	
	ofDrawCircle(ofGetWidth()/2 + distance * shiftedRibbon + amplitude * shiftedRibbon * sin(currentCircle * 0.01 + time),
				 currentCircle,
				 50 + 20 * sin(currentCircle * 0.005 + time + shiftedRibbon));
}

void SineColorRenderer::Reset()
{
	SineRibbonsVisualization::Reset();
	
	redModifier = 1;
	blueModifier = 1;
	greenModifier = 1;
	colorModifier = colorModifierDefault;
}
