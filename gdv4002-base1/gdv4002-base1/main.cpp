#include "Engine.h"
#include "Keys.h"
#include <bitset>


// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);
void myKeyboardHandler(GLFWwindow* window, int keys, int scancode, int action, int mods);



// Global Variables



int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games",1980, 1080);


	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//

	addObject("player1", 
		glm::vec2(0.5f, 0.5f), 
		glm::radians(15.0f), 
		glm::vec2(0.5f, 0.5f), 
		"Resources\\Textures\\peashooter.png");

	addObject("enemy",
		glm::vec2(-0.5f, -0.5f),
		glm::radians(15.0f),
		glm::vec2(0.5f, 0.5f),
		"resources\\Textures\\zombies.png");
		

	addObject("enemy",
		glm::vec2(-1.5f, -1.0f),
		glm::radians(15.0f),
		glm::vec2(0.5f, 0.5f),
		"resources\\Textures\\bucketHead.png");

	addObject("enemy",
		glm::vec2(1.0f, -1.0f),
		glm::radians(15.0f),
		glm::vec2(0.5f, 0.5f),
		"resources\\Textures\\imp.png");
	//
	// Set callback functions
	//
	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler);
	listObjectCounts();
	listGameObjectKeys();


	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

float enemyPhase[3] = { 0.0f, 0.0f, 0.0f };
float enemyPhaseVelocity[3] = 
{
 glm::radians(180.0f),
 glm::radians(70.0f),
 glm::radians(100.0f) };


std::bitset<5> keys{ 0x0 };

void myUpdate(GLFWwindow* window, double tDelta) {

	float PSRotation = glm::radians(180.0f);

	float BrownCoatSpin = glm::radians(2.0f);

	GameObject2D* PeaShooter = getObject("player1");

	if (PeaShooter != nullptr) {

		PeaShooter->orientation += PSRotation * tDelta;

		static float playerMass = 1.0f;
		static glm::vec2 playerVelocity = glm::vec2(0.0f, 0.0f);

		// sum forces
		glm::vec2 F = glm::vec2(0.0f, 0.0f);
		
		F += glm::vec2(0.0f, -0.01f);

		// calc acceleration
		
		glm::vec2 a = F / playerMass;

		// calc velocity

		playerVelocity = playerVelocity + a * (float)tDelta;

		// calc position

		PeaShooter->position = PeaShooter->position + playerVelocity * (float)tDelta;
		

		//movement 

		static float playerSpeed = 1.0f; // distance per second

		
		if (keys.test(Key::W) == true) {

			PeaShooter->position.y += playerSpeed * (float)tDelta;
		}

		if (keys.test(Key::A) == true) {
			
			PeaShooter->position.x -= playerSpeed * (float)tDelta;
		}
		
		if (keys.test(Key::S) == true) {

			PeaShooter->position.y -= playerSpeed * (float)tDelta;
		}
		
		if (keys.test(Key::D) == true) {

			PeaShooter->position.x += playerSpeed * (float)tDelta;
		}

 	}
	
	

	GameObjectCollection brownCoats = getObjectCollection("enemy");

	if (brownCoats.objectCount > 0) {
		
		for (int i = 0; i <= 2; i++) {
			brownCoats.objectArray[i]->orientation += BrownCoatSpin * tDelta;
			
				brownCoats.objectArray[i]->position.y = sinf(enemyPhase[i]); // assume phase stored in radians so no conversion needed

				enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;

		}
	
	}


}

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS) {

		// now check which key was pressed...
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the 
			// window(and quit)
				glfwSetWindowShouldClose(window, true);
			break;
		
		case GLFW_KEY_W:
			printf("w pressed\n");
			keys[Key::W] = true;
			break;

		case GLFW_KEY_A:
			printf("a pressed\n");
			keys[Key::A] = true;
			break;
		
		case GLFW_KEY_S:
			printf("s pressed\n");
			keys[Key::S] = true;
			break;

		case GLFW_KEY_D:
			printf("d pressed\n");
			keys[Key::D] = true;
			break;



		}
	}
	// If not pressed, check the key has just been released
	else if (action == GLFW_RELEASE) {
		
		switch (key)
		{
			// handle key release events

		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;

		}
	}
}




