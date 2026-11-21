//
//  SineColorRenderer.h
//  MusicVisualiser
//
//  Created by Johanna Sacher on 20.11.26.
//

#pragma once

#include "ofMain.h"
#include "VisualizationRenderer.h"

class SineColorRenderer : public VisualizationRenderer
{
	public:
		SineColorRenderer();
		void setup(std::string name, float &mainGuiHeight) override;
		void draw() override;
		
		ofParameter<int> numberOfRibbons;
		ofParameter<int> ribbonStart;
		ofParameter<float> distance;
		ofParameter<float> amplitude;
		ofParameter<float> colorModifierRed;
		ofParameter<float> colorModifierBlue;
		ofParameter<float> colorModifierGreen;
		
		ofxButton ResetButton;
	
	void Reset() override;
};
