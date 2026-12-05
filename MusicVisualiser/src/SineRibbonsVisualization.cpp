//
//  SineRibbonsVisualization.cpp
//  MusicVisualiser
//
//  Created by Johanna Sacher on 05.12.26.
//

#include "SineRibbonsVisualization.h"

SineRibbonsVisualization::SineRibbonsVisualization(){}

void SineRibbonsVisualization::setup(std::string name, float &mainGuiHeight)
{
	VisualizationRenderer::setup(name, mainGuiHeight);
	parameters.add(lerpValues.set("Interpolate Values", lerpDefault));
	parameters.add(numberOfRibbons.set("Ribbons", numberOfRibbonsDefault, 1, 25));
	parameters.add(distance.set("Distance", distanceDefault, 0, 500));
	parameters.add(amplitude.set("Amplitude", amplitudeDefault, 0, 400));
	parameters.add(indexShift.set("Shift down by", indexShiftDefault, 1, 10));
	parameters.add(colorModifier.set("Color", colorModifierDefault, 0, 0.1));
	
}

void SineRibbonsVisualization::draw()
{
	auto time = ofGetElapsedTimef();
	auto val = ofSoundGetSpectrum(bandsToGet);
	auto screenHeight = ofGetHeight();
	int circlesPerBand = glm::ceil(screenHeight / bandsToGet) + 1;
	int bandCounter = 0;
	
	for (int ribbon = 0; ribbon < numberOfRibbons; ribbon++)
	{
		// Shift the ribbons so the appear symmetrical around the middle of the screen (width)
		int xMiddle = glm::floor(numberOfRibbons/2);
		int xRibbon = ribbon - xMiddle;
		
		if(numberOfRibbons % 2 == 0 && ribbon >= xMiddle)
		{
			xRibbon += 1;
		}
		
		for (int y = 0; y < screenHeight; y += circlesPerBand)
		{
			auto shiftedIndex = (bandCounter - bandsToGet/indexShift) % bandsToGet;
			for (int i = 0; i < circlesPerBand; i++)
			{
				float spectrumValue = val[shiftedIndex];
				if (lerpValues)
				{
					spectrumValue = LerpSpectrumValues(circlesPerBand, i, val, shiftedIndex);
				}
				Render(time, spectrumValue, screenHeight, circlesPerBand, bandCounter, xRibbon, y+i);
			}
			bandCounter += 1;
		}
	}
}

void SineRibbonsVisualization::Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle){}

float SineRibbonsVisualization::LerpSpectrumValues(int circlesPerBand, int circleIndex, float *spectrumValues, int valueIndex)
{
	// Interpolation between the values so the change is a bit smoother
	float lerpedRadius;
	
	bool evenNumberOfCircles = circlesPerBand % 2 == 0;
	int halfTheCircles = glm::floor(circlesPerBand/2);
	int stepsToMiddle = glm::ceil(circlesPerBand / 2);
	
	if(!evenNumberOfCircles)
	{
		float step = ((circleIndex % stepsToMiddle) + 1) / stepsToMiddle;
		if(circleIndex < halfTheCircles)
		{
			lerpedRadius = ofLerp(spectrumValues[valueIndex-1], spectrumValues[valueIndex], step);
		}
		else if(circleIndex > halfTheCircles)
		{
			lerpedRadius = ofLerp(spectrumValues[valueIndex], spectrumValues[valueIndex + 1], step);
		}
		else
		{
			lerpedRadius = spectrumValues[valueIndex];
		}
	}
	else
	{
		if(circleIndex < halfTheCircles -1)
		{
			lerpedRadius = ofLerp(spectrumValues[valueIndex-1], spectrumValues[valueIndex], (circleIndex+1) / stepsToMiddle);
		}
		else if(circleIndex > halfTheCircles + 1)
		{
			lerpedRadius = ofLerp(spectrumValues[valueIndex], spectrumValues[valueIndex + 1], (circleIndex % stepsToMiddle) / stepsToMiddle);
		}
		else
		{
			lerpedRadius = spectrumValues[valueIndex];
		}
	}
	return lerpedRadius;
}

void SineRibbonsVisualization::Reset()
{
	numberOfRibbons = numberOfRibbonsDefault;
	distance = distanceDefault;
	amplitude = amplitudeDefault;
	lerpValues = lerpDefault;
	indexShift = indexShiftDefault;
}


