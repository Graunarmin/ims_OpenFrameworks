//
//  SineRadiusRenderer.cpp
//  MusicVisualiser
//
//  Created by Johanna Sacher on 20.11.26.
//
#include "SineRadiusRenderer.h"

SineRadiusRenderer::SineRadiusRenderer(){}

void SineRadiusRenderer::setup(std::string name, float &mainGuiHeight)
{
	lerpDefault = false;
	numberOfRibbonsDefault = 3;
	distanceDefault = 200;
	amplitudeDefault = 70;
	indexShiftDefault = 5;
	colorModifierDefault = 0.001;
	
	SineRibbonsVisualization::setup(name, mainGuiHeight);
	
	parameters.add(radiusModifier.set("Radius", 0.1, 0, 1));
	
}

void SineRadiusRenderer::Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle)
{
	ofSetColor(127 + 127 * sin(currentCircle * 0.02 + time + shiftedRibbon),
			   127 + 127 * sin(currentCircle * (0.02 + colorModifier) + time + shiftedRibbon),
			   127 + 127 * sin(currentCircle * (0.02 + colorModifier * shiftedRibbon) + time + shiftedRibbon));
	
	ofDrawCircle(ofGetWidth()/2 + distance * shiftedRibbon + amplitude * sin(currentCircle * 0.01 + time + shiftedRibbon),
				 currentCircle,
				 50 + 20 * sin((spectrumValue * bandCounter + bandCounter) * radiusModifier + time + shiftedRibbon));
}

void SineRadiusRenderer::Reset()
{
	SineRibbonsVisualization::Reset();
	radiusModifier = 0.2;
	colorModifier = colorModifierDefault;
}
