/*
Project Description:
Johanna Sacher 2026
https://github.com/Graunarmin
Sources:
 Daniel Buzzo: https://github.com/danbz/art-and-code/blob/master/openFrameworks/music-for-homemade-airports/src/ofApp.cpp
 Sound Samples: https://reverbmachine.com/blog/deconstructing-brian-eno-music-for-airports
 To fix the OS-X Problem where ofGetSoundSpectrum was not implemented: https://forum.openframeworks.cc/t/ofsoundgetspectrum-not-implemented-on-this-platform-on-osx/45398/4
*/

#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup()
{
	m_totalSampleCount = 8;
	m_sampleSpeed = 1;
	m_samplePan = 0;
	LoadSamples();

	m_showProgress = true;
	m_showHelp = true;
	m_showGui = true;
	
	m_autoPlayOn = true;
	m_autoPlayTempo = 0;
	m_autoPlayMinTempo = 4000;
	m_autoPlayMaxTempo = 6000;
	
	m_currentTime = ofGetSystemTimeMillis();
	
	m_progressX = 250;
	m_helpX = 10;
	m_helpYbottomOffset = 20;
	
	ofSetCircleResolution(100);
	
	m_visualizationIndex = 0;
	//ofSetBackgroundAuto(false); // the screen won't be cleared anymore if set to false
	ofEnableAlphaBlending(); //on by default?
	ofBackground(0, 0, 0);
	
	// ---- OSC REMOTE CONTROL ----
	controller = RemoteControl();
	controller.Setup(m_autoPlayOn, m_sampleSpeed, m_samplePan, m_visualizationIndex);
	
	ofAddListener(controller.OnSpeedChanged, this, &ofApp::UpdateSpeedTo);
	ofAddListener(controller.OnPanChanged, this, &ofApp::UpdatePanTo);
	ofAddListener(controller.OnAutoPlayChanged, this, &ofApp::UpdateAutoPlayTo);
	ofAddListener(controller.OnNewSampleSelected, this, &ofApp::OnSampleTrackSelected);
	ofAddListener(controller.OnVisuStyleChanged, this, &ofApp::UpdateVisuStyleTo);
	
	// ---- GUI SETUP ----
	gui.setup("Sound Settings");
	gui.setDefaultWidth(230); //Why does this only change the width of the three other panels???
	
	gui.add(m_autoPlayOn.setup("Autoplay", true));
	gui.add(m_samplePan.set("Pan",0, -1, 1));
	gui.add(m_sampleSpeed.set("Speed", 1, 0.1, 2));
	
	visuStylesDropdown = std::make_unique<ofxIntDropdown>("Choose Style");
	visuStylesDropdown -> disableMultipleSelection();
	visuStylesDropdown -> enableCollapseOnSelection();
	visuStylesDropdown -> add(0, "Spectrum Wheel");
	visuStylesDropdown -> add(1, "Sine Wave – Radius");
	visuStylesDropdown -> add(2, "Sine Wave – Color");
	visuStylesDropdown -> add(3, "Sine Wave - Amplitude");
	gui.add(visuStylesDropdown.get());
	visuStylesDropdown -> setSelectedValueByIndex(m_visualizationIndex, false);
	
	gui.add(ResetButton.setup("Reset"));
	
	// gui events
	m_autoPlayOn.addListener(this, &ofApp::NotifyOscOnAutoplayChange);
	m_samplePan.addListener(this, &ofApp::NotifyOscOnPanChange);
	m_sampleSpeed.addListener(this, &ofApp::NotifyOscOnSpeedChange);
	visuStylesDropdown -> addListener(this, &ofApp::OnGuiVisuStyleChanged);
	ResetButton.addListener(this, &ofApp::OnSettingsReset);
	
	// Sub-Panels for the visualizations
	float guiHeight = gui.getHeight();
	
	rendererWheel = WheelRenderer();
	rendererWheel.setup("Spectrum Wheel", guiHeight);
	wheelPanel.setup("Visualization Settings", "settings.xml", 10, guiHeight + 20);
	wheelPanel.add(rendererWheel.parameters);
	wheelPanel.add(rendererWheel.ResetButton.setup("Reset"));
	rendererWheel.ResetButton.addListener(this, &ofApp::OnWheelReset);
	
	rendererRadius = SineRadiusRenderer();
	rendererRadius.setup("Sine Wave - Radius", guiHeight);
	sineRadiusPanel.setup("Visualization Settings", "settings.xml", 10, guiHeight + 20);
	sineRadiusPanel.add(rendererRadius.parameters);
	sineRadiusPanel.add(rendererRadius.ResetButton.setup("Reset"));
	rendererRadius.ResetButton.addListener(this, &ofApp::OnSineRadiusReset);
	
	rendererColor = SineColorRenderer();
	rendererColor.setup("Sine Wave – Color", guiHeight);
	sineColorPanel.setup("Visualization Settings", "settings.xml", 10, guiHeight + 20);
	sineColorPanel.add(rendererColor.parameters);
	sineColorPanel.add(rendererColor.ResetButton.setup("Reset"));
	rendererColor.ResetButton.addListener(this, &ofApp::OnSineColorReset);
	
	rendererAmplitude = SineAmplitudeRenderer();
	rendererAmplitude.setup("Sine Wave - Amplitude", guiHeight);
	sineAmplitudePanel.setup("Visualization Settings", "settings.xml", 10, guiHeight + 20);
	sineAmplitudePanel.add(rendererAmplitude.parameters);
	sineAmplitudePanel.add(rendererAmplitude.ResetButton.setup("Reset"));
	rendererAmplitude.ResetButton.addListener(this, &ofApp::OnSineAmplitudeReset);

}


//--------------------------------------------------------------
// update() is always called before draw() so ... every frame I guess?
void ofApp::update()
{
	controller.Update();
	
	if(m_autoPlayOn)
	{
		AutoPlay();
	}
}

//--------------------------------------------------------------
// draw() is called after update()
void ofApp::draw()
{
	if(!ofGetBackgroundAuto())
	{
		FadeOutBackground();
	}
	
	ofSetColor(255);
	
	if(m_showProgress)
	{
		DrawProgressBars();
	}
	if(m_showHelp)
	{
		WriteHelpText();
	}
	if(m_showGui)
	{
		gui.draw();
	}
	
	if(m_visualizationIndex == 1)
	{
		rendererRadius.draw();
		if(m_showGui)
		{
			sineRadiusPanel.draw();
		}
	}
	else if(m_visualizationIndex == 2)
	{
		rendererColor.draw();
		if(m_showGui)
		{
			sineColorPanel.draw();
		}
	}
	else if (m_visualizationIndex == 3)
	{
		rendererAmplitude.draw();
		if(m_showGui)
		{
			sineAmplitudePanel.draw();
		}
	}
	else
	{
		rendererWheel.draw();
		if(m_showGui)
		{
			wheelPanel.draw();
		}
		
	}

}

//--------------------------------------------------------------
void ofApp::exit()
{
	std::cout << "Removing Listeners ... " << std::endl;
	ofRemoveListener(controller.OnPanChanged, this, &ofApp::UpdatePanTo);
	ofRemoveListener(controller.OnSpeedChanged, this, &ofApp::UpdateSpeedTo);
	ofRemoveListener(controller.OnAutoPlayChanged, this, &ofApp::UpdateAutoPlayTo);
	ofRemoveListener(controller.OnNewSampleSelected, this, &ofApp::OnSampleTrackSelected);
	ofRemoveListener(controller.OnVisuStyleChanged, this, &ofApp::UpdateVisuStyleTo);
	
	m_autoPlayOn.removeListener(this, &ofApp::NotifyOscOnAutoplayChange);
	m_samplePan.removeListener(this, &ofApp::NotifyOscOnPanChange);
	m_sampleSpeed.removeListener(this, &ofApp::NotifyOscOnSpeedChange);
	visuStylesDropdown -> removeListener(this, &ofApp::OnGuiVisuStyleChanged);
	ResetButton.removeListener(this, &ofApp::OnSettingsReset);
	
	rendererWheel.ResetButton.removeListener(this, &ofApp::OnWheelReset);
	rendererRadius.ResetButton.removeListener(this, &ofApp::OnSineRadiusReset);
	rendererColor.ResetButton.removeListener(this, &ofApp::OnSineColorReset);
	rendererAmplitude.ResetButton.removeListener(this, &ofApp::OnSineAmplitudeReset);
	
	std::cout << "Exiting Application" << std::endl;
}

// ---- SAMPLE MANAGEMENT: LOADING & PLAYING ---
void ofApp::LoadSamples()
{
	m_samples.clear();
	
	for(int i = 0; i < m_totalSampleCount; i++)
	{
		ofSoundPlayer sample;
		m_samplePath = std::format("Piano_cut/Eno-Piano-0{}_cut.wav", i+1);
		std::cout << "loading " << m_samplePath << std::endl;
		sample.load(m_samplePath);
		sample.setMultiPlay(true); //MultiPlay allows for multiple instances of the same sample to play at the same time, so you can start the same sample again, even while another instance of it is still playing.
		m_samples.push_back(sample);
	}
}

void ofApp::PlaySampleAt(int index)
{
	if(m_samples.size() >= index + 1)
	{
		auto sample = m_samples[index];
		sample.setSpeed(m_sampleSpeed);
		sample.setPan(m_samplePan);
		sample.play();
	}
	else
	{
		std::cout << index << " is not a valid sample in the current selection";
	}
}

void ofApp::OnSampleTrackSelected(int &buttonNumber)
{
	PlaySampleAt(buttonNumber-1);
}

// ---- HELP & DEBUG
void ofApp::DrawProgressBars()
{
	for (int i = 0; i < m_totalSampleCount; i++) {
		if(m_samples[i].isPlaying())
		{
			ofDrawRectangle(m_progressX + 90, (i*20) + 7, //starting point x,y
							ofMap(m_samples[i].getPosition(), 0, 1, 20, ofGetWidth()-(m_progressX + 110)), //width
							18); //height
			ofDrawBitmapStringHighlight("sample " + ofToString(i + 1 ) + ":",
										m_progressX, (i+1) * 20);
		}
		else
		{
			ofDrawBitmapString("sample " + ofToString(i + 1 ) + ":",
							   m_progressX, (i+1) * 20);
		}
	}
}

void ofApp::WriteHelpText()
{
	auto screenHeight = ofGetHeight();
	
	ofDrawBitmapString("Play Samples with '1'-'8'", m_helpX, screenHeight - m_helpYbottomOffset - 200);
	ofDrawBitmapString("Toggle Autoplay with 'a'", m_helpX, screenHeight - m_helpYbottomOffset - 160);
	if(m_autoPlayOn)
	{
		ofDrawBitmapString("Auto play is ON", m_helpX, screenHeight - m_helpYbottomOffset - 180);
		ofDrawBitmapString("Next Sample in " + ofToString(((m_currentTime + m_autoPlayTempo) - ofGetSystemTimeMillis())/1000), m_helpX, screenHeight - m_helpYbottomOffset - 140);
	}
	else
	{
		ofDrawBitmapString("Auto play is OFF", m_helpX, screenHeight - m_helpYbottomOffset - 180);
	}
	ofDrawBitmapString("Speed for next sample is " + ofToString(m_sampleSpeed), m_helpX, screenHeight - m_helpYbottomOffset - 120);
	ofDrawBitmapString("Pan for next sample is " + ofToString(m_samplePan), m_helpX, screenHeight - m_helpYbottomOffset - 100);
	
	ofDrawBitmapString("Toggle GUI with 'g'", m_helpX, screenHeight - m_helpYbottomOffset - 60);
	ofDrawBitmapString("Toggle progress with 'p'", m_helpX, screenHeight - m_helpYbottomOffset - 40);
	ofDrawBitmapString("Toggle help with 'h'", m_helpX, screenHeight - m_helpYbottomOffset - 20);
	ofDrawBitmapString("Toggle fullscreen with 'f'", m_helpX, screenHeight - m_helpYbottomOffset);
}
	
// ---- AUTO PLAY ----
void ofApp::AutoPlay()
{
	if(ofGetSystemTimeMillis() > m_currentTime + m_autoPlayTempo)
	{
		m_nextSampleIndex = ofRandom(m_totalSampleCount);
		PlaySampleAt(m_nextSampleIndex);
		m_currentTime = ofGetSystemTimeMillis();
		auto tempoModifier = m_sampleSpeed * (-2000) + 2000;
		m_autoPlayTempo = ofRandom(m_autoPlayMinTempo + tempoModifier, m_autoPlayMaxTempo + tempoModifier);
	}
}

void ofApp::UpdateAutoPlayTo(bool &newValue)
{
	m_autoPlayOn = newValue;
}

void ofApp::ToggleAutoPlay()
{
	m_autoPlayOn = !m_autoPlayOn;
	controller.SendAutoPlayChangeFeedback(m_autoPlayOn);
}

void ofApp::NotifyOscOnAutoplayChange(bool &newValue)
{
	controller.SendAutoPlayChangeFeedback(m_autoPlayOn);
}

// ---- SPEED ----
void ofApp::UpdateSpeedBy(float amount)
{
	m_sampleSpeed += amount;
	controller.SendSpeedChangeFeedback(m_sampleSpeed);
}
void ofApp::UpdateSpeedTo(float &newSpeed)
{
	m_sampleSpeed = glm::round(newSpeed*10)/10;
}

void ofApp::NotifyOscOnSpeedChange(float &newSpeed)
{
	// the gui directly changes the speed value m_sampleSpeed, so in this case, we don't need to update it.
	controller.SendSpeedChangeFeedback(m_sampleSpeed);
}

// ---- PAN ----

void ofApp::UpdatePanBy(float amount)
{
	m_samplePan += amount;
	controller.SendPanChangeFeedback(m_samplePan);
}
void ofApp::UpdatePanTo(float &newPan)
{
	m_samplePan = glm::round(newPan*10)/10;
}

void ofApp::NotifyOscOnPanChange(float &newPan)
{
	controller.SendPanChangeFeedback(m_samplePan);
}

// ---- VISUALIZATION ----
void ofApp::UpdateVisuStyleTo(int &index)
{
	m_visualizationIndex = index;
	if(index == 1 || index == 2 || index == 3){
		ofSetBackgroundAuto(true);
	}
	else
	{
		ofSetBackgroundAuto(false);
	}
	visuStylesDropdown -> setSelectedValueByIndex(index, false);
}

void ofApp::OnVisuStyleChangedManual(int index)
{
	UpdateVisuStyleTo(index);
	controller.SendVisuChangeFeedback(m_visualizationIndex);
}

void ofApp::OnGuiVisuStyleChanged(int &index)
{
	OnVisuStyleChangedManual(index);
}

void ofApp::FadeOutBackground()
{
	ofSetColor(0, 0, 0, 38);
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());
}

void ofApp::OnSettingsReset()
{
	float pan = 0;
	UpdatePanTo(pan);
	NotifyOscOnPanChange(pan);
	
	float speed = 1;
	UpdateSpeedTo(speed);
	NotifyOscOnSpeedChange(speed);
}

void ofApp::OnWheelReset()
{
	rendererWheel.Reset();
}

void ofApp::OnSineRadiusReset()
{
	rendererRadius.Reset();
}

void ofApp::OnSineColorReset()
{
	rendererColor.Reset();
}

void ofApp::OnSineAmplitudeReset()
{
	rendererAmplitude.Reset();
}


//---------------- OF EVENTS -------------------
void ofApp::keyPressed(int key)
{
	switch (key) {
		case 'f':
			ofToggleFullscreen();
			break;
			
		case '1':
			PlaySampleAt(0);
			break;
		case '2':
			PlaySampleAt(1);
			break;
		case '3':
			PlaySampleAt(2);
			break;
		case '4':
			PlaySampleAt(3);
			break;
		case '5':
			PlaySampleAt(4);
			break;
		case '6':
			PlaySampleAt(5);
			break;
		case '7':
			PlaySampleAt(6);
			break;
		case '8':
			PlaySampleAt(7);
			break;
		case '9':
			PlaySampleAt(8);
			break;
		
		case 'a':
			ToggleAutoPlay();
			break;
		case 'h':
			m_showHelp = !m_showHelp;
			break;
		case 'g':
			m_showGui = !m_showGui;
			break;
		case 'p':
			m_showProgress = !m_showProgress;
			break;
			
		case 'w':
			OnVisuStyleChangedManual(0);
			break;
		case 'r':
			OnVisuStyleChangedManual(1);
			break;
		case 'c':
			OnVisuStyleChangedManual(2);
			break;
			
		case OF_KEY_LEFT:
			if(m_samplePan > -1.0f)
			{
				UpdatePanBy(-0.1f);
			}
			break;
		case OF_KEY_RIGHT:
			if(m_samplePan < 1.0f)
			{
				UpdatePanBy(0.1f);
			}
			break;
		case OF_KEY_UP:
			if(m_sampleSpeed < 2.0f)
			{
				UpdateSpeedBy(0.1f);
			}
			break;
		case OF_KEY_DOWN:
			if(m_sampleSpeed > 0.1)
			{
				UpdateSpeedBy(-0.1f);
			}
			break;
			
		default:
			break;
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
