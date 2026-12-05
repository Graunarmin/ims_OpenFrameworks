//
//  SineAmplitudeRenderer.h
//  MusicVisualiser
//
//  Created by Johanna Sacher on 05.12.26.
//

#pragma once

#include "ofMain.h"
#include "SineRibbonsVisualization.h"

class SineAmplitudeRenderer : public SineRibbonsVisualization
{
public:
	SineAmplitudeRenderer();
	void setup(std::string name, float &mainGuiHeight) override;
	
protected:
	void Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle) override;

};
