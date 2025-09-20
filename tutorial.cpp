#define SDL_MAIN_USE_CALLBACKS 1
#define CIRCLE_DRAW_SIDES 32
#define CIRCLE_DRAW_SIDES_LEN CIRCLE_DRAW_SIDES + 1 
#define SPEED_OF_SOUND 343 //in meters/second
//thus, a unit in this model is one meter

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "utility.h"
#include "shapes.h"

typedef struct {
     SDL_Window *window;
     SDL_Renderer *renderer;
     SDL_AudioStream *stream;
     int current_sine_sample;
     Uint64 last_step;
     
} AppState;

vec3 origin = vec3(50,50,0);
vec3 mouth;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]){
    int i;

    SDL_AudioSpec spec;

    hittable_list world;

    world.add(make_shared<plane>(vec3(0,-1,0),point3(0,343,0)));

    AppState *as = (AppState *)SDL_calloc(1,sizeof(AppState));
    if(!as){return SDL_APP_FAILURE;}
    *appstate = as;

    as->current_sine_sample=0;
    
    SDL_SetAppMetadata("Example Rendered Primitives","1.0","a");
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
        SDL_Log("Couldn't intialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if(!SDL_CreateWindowAndRenderer("examples/render/primitives",
                                    640,480,0,&as->window,&as->renderer)){
        SDL_Log("Couldn't create window/renderer: %s",SDL_GetError());
    }

    spec.channels = 1;
    spec.format = SDL_AUDIO_F32;
    spec.freq = 8000;
    as->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&spec,NULL,NULL);
    if(!as->stream){
        SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_ResumeAudioStreamDevice(as->stream); 

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate,SDL_Event *event){
    if(event->type==SDL_EVENT_QUIT){
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

static void drawCircle(SDL_Renderer *renderer, float r, float x, float y)
{
    float ang;
    SDL_FPoint points[CIRCLE_DRAW_SIDES_LEN];
    int i;
    for (i = 0; i < CIRCLE_DRAW_SIDES_LEN; i++) {
        ang = 2.0f * SDL_PI_F * (float)i / (float)CIRCLE_DRAW_SIDES;
        points[i].x = x + r * SDL_cosf(ang);
        points[i].y = y + r * SDL_sinf(ang);
    }
    SDL_RenderLines(renderer, (const SDL_FPoint*)&points, CIRCLE_DRAW_SIDES_LEN);
}


SDL_AppResult SDL_AppIterate(void *appstate){
    AppState *as = (AppState *)appstate;
    SDL_Renderer *renderer = as->renderer;
    SDL_AudioStream *stream = as->stream;

    float now = SDL_GetTicks();
    float time_elapsed = now - as->last_step;

    SDL_FRect rect;
    SDL_FRect back;

    SDL_SetRenderDrawColor(renderer,33,33,33,SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    //front screen
    SDL_SetRenderDrawColor(renderer,0,0,255,SDL_ALPHA_OPAQUE);
    rect.x = rect.y = 50;
    rect.w = 440;
    rect.h = 280;
    SDL_RenderFillRect(renderer,&rect);

    //back screen
    SDL_SetRenderDrawColor(renderer,0,255,0,SDL_ALPHA_OPAQUE);
    back.x = 550;
    back.y = 170;
    back.w = 440/8;
    back.h = 280/8;
    SDL_RenderFillRect(renderer,&back);
    
    //lines
    SDL_RenderLine(renderer,rect.x,rect.y,back.x,back.y);
    SDL_RenderLine(renderer,rect.x+rect.w,rect.y,back.x+back.w,back.y);
    SDL_RenderLine(renderer,rect.x,rect.y+rect.h,back.x,back.y+back.h);
    SDL_RenderLine(renderer,rect.x+rect.w,rect.y+rect.h,back.x+back.w,back.h+back.y);

    drawCircle (renderer,100,(50+time_elapsed),120);

    const int minimum_audio = (8000*sizeof(float))/2;
    if(SDL_GetAudioStreamQueued(stream)<minimum_audio){
        static float samples[512]; 
        int i;

        for(i=0; i<SDL_arraysize(samples);i++){
            const int freq = 440;
            const float phase = as->current_sine_sample*freq/8000.0f;
            samples[i] = SDL_sinf(phase*2*SDL_PI_F);
            as->current_sine_sample++;
        }

        as->current_sine_sample %=8000;

        SDL_PutAudioStreamData(stream,samples,sizeof(samples));
    }
    
    //mouth and ears
    SDL_SetRenderDrawColor(renderer,255,0,0,SDL_ALPHA_OPAQUE);
    rect.x = rect.y = 75;
    rect.w = rect.h = 50;
    SDL_RenderFillRect(renderer,&rect);

    rect.x += 75;
    rect.y += 75;
    rect.w /= 2;
    rect.h /= 2;
    SDL_RenderFillRect(renderer,&rect);


    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate,SDL_AppResult result){

}