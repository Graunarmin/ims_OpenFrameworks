//
//  SineRibbonsVisualization.h
//  MusicVisualiser
//
//  Created by Johanna Sacher on 05.12.26.
//

#pragma once

#include "ofMain.h"
#include "VisualizationRenderer.h"

class SineRibbonsVisualization : public VisualizationRenderer
{
	public:
		SineRibbonsVisualization();
		void setup(std::string name, float &mainGuiHeight) override;
		void draw() override;
		void Reset() override;
		
		ofParameter<int> numberOfRibbons;
		ofParameter<float> distance;
		ofParameter<float> amplitude;
		ofParameter<float> colorModifier;
		ofParameter<bool> lerpValues;
		ofParameter<int> indexShift;
	
		ofxButton ResetButton;
		
	protected:
		virtual void Render(float time, float spectrumValue, int screenHeight, int circlesPerBand, int bandCounter, int shiftedRibbon, int currentCircle);
		virtual float LerpSpectrumValues(int circlesPerBand, int circleIndex, float *spectrumValues, int valueIndex);
	
		float numberOfRibbonsDefault;
		float distanceDefault;
		float amplitudeDefault;
		float colorModifierDefault;
		bool lerpDefault;
		int indexShiftDefault;
};
