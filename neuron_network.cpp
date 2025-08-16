#include <SDL2/SDL.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iostream>

struct Neuron {
  float x, y;     // Position for visualization
  double potential;    // Membrane potential
  double threshold; //Firing threshold
  bool fired;   // did it fired this step?
};

struct Synapse {
  Neuron* from;
  Neuron* to;
  double weight;
};

struct Network {
  std::vector<Neuron> neurons;
  std::vector<Synapse> synapses;
};

// Initialize a random network
void initNetwork(Network &net, int nNeurons, int connectionsPerNeuron) {
  std::srand(std::time(nullptr));
  for (int i = 0; i < nNeurons; ++i) {
    net.neurons.push_back({
        float(rand() % 800), float(rand() % 600), 0.0, 1.0 + (rand() % 100)/100.0, false
        });
  }

  for (Neuron &n : net.neurons) {
    for (int i = 0; i < connectionsPerNeuron; ++i) {
      int targetIndex = rand() % net.neurons.size();
      if (&n != &net.neurons[targetIndex]) {
        net.synapses.push_back({&n, &net.neurons[targetIndex], (rand() % 100) / 100.0});
      }
    }
  }
}

// Simulation step
void updatesNetwork(Network &net) {
  // Reset Firing
  for (Neuron &n : net.neurons) n.fired = false;

  // random input spikes
  for (Neuron &n : net.neurons) {
    n.potential += (rand() % 100 < 5) ? 1.0 : 0.0;
  }

  // propagate spikes
  for (Synapse &s : net.synapses) {
    if (s.from->potential >= s.from->threshold) {
      s.to->potential += s.weight;
      s.from->fired = true;
    }
  }

  // Check firing and reset"+potential if fired
  for (Neuron &n : net.neurons) {
    if (n.potential >= n.threshold) {
      n.fired = true;
      n.potential = 0.0; //reset
    }
  }
}

void drawNetwork(Network &net, SDL_Renderer* renderer) {
  SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
  SDL_RenderClear(renderer);

  // Draw synapses
  SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
  for (Synapse &s : net.synapses) {
    SDL_RenderDrawLine(renderer, int(s.from->x), int(s.from->y), int(s.to->x), int(s.to->y));
  }

  // Draw neurons
  for (Neuron &n : net.neurons) {
    if (n.fired)
      SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    else
      SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);

    SDL_Rect rect = {int(n.x) - 5, int(n.y) - 5, 10, 10};
    SDL_RenderFillRect(renderer, &rect);
  }

  SDL_RenderPresent(renderer);
}

int main () {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window* window = SDL_CreateWindow("Neural Network c", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1270, 725, SDL_WINDOW_SHOWN);
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Network net;
  initNetwork(net, 20, 3); // 20 neurons, 3 connections each

  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT)
        running = false;
    }

    updatesNetwork(net);
    drawNetwork(net, renderer);

    SDL_Delay(50); // 20fps
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0; 
}
