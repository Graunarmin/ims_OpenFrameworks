//
//  SineRadiusRenderer.h
//  MusicVisualiser
//
//  Created by Johanna Sacher on 20.11.26.
//

#pragma once

#include "ofMain.h"
#include "SineRibbonsVisualization.h"

class SineRadiusRenderer : public SineRibbonsVisualization
{
	public:
		SineRadiusRenderer();
		void setup(std::string name, float &mainGuiHeight) override;
		void Reset() override;
		
		ofParameter<float> radiusModifier;
	
	protected:
		void Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle) override;
};
