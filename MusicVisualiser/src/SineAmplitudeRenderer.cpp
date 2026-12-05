//
//  SineAmplitudeRenderer.cpp
//  MusicVisualiser
//
//  Created by Johanna Sacher on 05.12.26.
//

#include "SineAmplitudeRenderer.h"

SineAmplitudeRenderer::SineAmplitudeRenderer(){}

void SineAmplitudeRenderer::setup(std::string name, float &mainGuiHeight)
{
	lerpDefault = false;
	numberOfRibbonsDefault = 1;
	distanceDefault = 100;
	amplitudeDefault = 100;
	indexShiftDefault = 4;
	
	SineRibbonsVisualization::setup(name, mainGuiHeight);
}

void SineAmplitudeRenderer::Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle)
{
	ofSetColor(127 + 127 * sin(currentCircle * 0.02 + time + shiftedRibbon),
			   127 + 127 * sin(currentCircle * (0.021 + colorModifier) + time + shiftedRibbon),
			   127 + 127 * sin(currentCircle * (0.022 + colorModifierDefault) + time + shiftedRibbon));
	
	ofDrawCircle(ofGetWidth()/2 + distance * shiftedRibbon + amplitude * (spectrumValue + 1) * sin(currentCircle * 0.01 + time),
				 currentCircle,
				 40 + 30 * sin(currentCircle * 0.005 + time + shiftedRibbon));
}
