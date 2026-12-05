//
//  SineColorRenderer.h
//  MusicVisualiser
//
//  Created by Johanna Sacher on 20.11.26.
//

#pragma once

#include "ofMain.h"
#include "SineRibbonsVisualization.h"

class SineColorRenderer : public SineRibbonsVisualization
{
	public:
		SineColorRenderer();
		void setup(std::string name, float &mainGuiHeight) override;
		void Reset() override;
		
		ofParameter<float> redModifier;
		ofParameter<float> greenModifier;
		ofParameter<float> blueModifier;
		
	protected:
		void Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle) override;
};
