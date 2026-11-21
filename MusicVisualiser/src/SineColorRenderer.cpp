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
	VisualizationRenderer::setup(name, mainGuiHeight);
	
	parameters.add(numberOfRibbons.set("Ribbons", 3, 1, 15));
	parameters.add(ribbonStart.set("Start at", -1, -15, 0));
	parameters.add(distance.set("Distance", 100, 0, 500));
	parameters.add(amplitude.set("Amplitude", 100, 1, 400));
	parameters.add(colorModifierRed.set("Red Modifier", 1, 0.001, 2));
	parameters.add(colorModifierBlue.set("Blue Modifier", 1, 0.001, 2));
	parameters.add(colorModifierGreen.set("Green Modifier", 1, 0.001, 2));
	
}

void SineColorRenderer::draw()
{
	float time = ofGetElapsedTimef();
	auto val = ofSoundGetSpectrum(bandsToGet);
	auto screenHeight = ofGetHeight();
	
	int circlesPerBand = glm::ceil(screenHeight/bandsToGet) + 1;
	
	int bandCounter = 0;
	
	for(int ribbon = ribbonStart; ribbon < (numberOfRibbons + ribbonStart); ribbon++)
	{
		for(int p = 0; p < screenHeight; p += circlesPerBand)
		{
			//shifting the index so the lower frequencys are not cut off at the top but are rather starting around 1/4 of the screen height (from the top down)
			auto shiftedIndex = (bandCounter - bandsToGet/4) % bandsToGet;
			
			for (int i = 0; i < circlesPerBand; i++)
			{
				ofSetColor(127 + 127 * sin(bandCounter * (val[shiftedIndex] * colorModifierRed + 0.01) + time),
						   127 + 127 * sin(bandCounter * (val[shiftedIndex] * colorModifierBlue + 0.011) + time),
						   127 + 127 * sin(bandCounter * (val[shiftedIndex] * colorModifierGreen + 0.012) + time));
				
				ofDrawCircle(ofGetWidth()/2 + amplitude * ribbon * sin((p + i) * 0.01 + time) + ribbon * distance,
							 (p + i),
							 50 + 30 * sin((p + i) * 0.005 + time + ribbon));
				
			}
			bandCounter += 1;
		}
	}
}

void SineColorRenderer::Reset()
{
	VisualizationRenderer::Reset();
	
	numberOfRibbons = 3;
	ribbonStart = -1;
	distance = 100;
	amplitude = 100;
	colorModifierRed = 1;
	colorModifierBlue = 1;
	colorModifierGreen = 1;
}
