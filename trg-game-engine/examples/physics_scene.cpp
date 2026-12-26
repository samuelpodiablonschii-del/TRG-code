#include "trg_game_engine.h"
#include <cstdio>
int main(){
  trg_engine_config config=trg_engine_default_config();
  trg_engine *engine=trg_engine_create(&config);
  if(!engine)return 1;
  if(!trg_engine_has_physics(engine)){
    std::puts("Build with TRG_GAME_ENGINE_WITH_JOLT=ON to run this example.");
    trg_engine_destroy(engine);return 0;
  }
  uint32_t floor_id=trg_engine_add_body(engine,TRG_ENGINE_BOX,{0,-.5f,0},{20,1,20},0,1);
  uint32_t ball_id=trg_engine_add_body(engine,TRG_ENGINE_SPHERE,{0,5,0},{.5f,0,0},1,0);
  if(!floor_id||!ball_id){trg_engine_destroy(engine);return 2;}
  for(int frame=0;frame<180;++frame){
    trg_engine_step(engine,1.0/60.0);
    trg_vec3 position{};
    if(trg_engine_get_position(engine,ball_id,&position)&&frame%30==0)
      std::printf("frame=%d y=%.3f\n",frame,position.y);
  }
  trg_engine_destroy(engine);return 0;
}
