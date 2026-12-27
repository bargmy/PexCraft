#define main pexcraft_main
#include "../main_sdl2.c"
#undef main
#include <assert.h>

/* Compare the two-sided ice mesh against the single visible face. Both
   camera directions must agree regardless of how faces were queued. */
static int sample_ice(int below, int both, int reverse) {
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    FlatRenderSectionRef ref = {cx, cz, 4, 0};
    g_flat_world_chunk_generated[cz][cx] = g_flat_chunk_light_ready[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    g_flat_section_valid[4][cz][cx] = 1;
    g_flat_section_skip_pass[4][cz][cx][1] = 0;
    FlatDirectMeshBuilder mesh;
    flat_direct_begin(&mesh);
    if (both == 2) {
        assert(liquid_face_exposed(0,63,0,1));
        emit_liquid_block_faces(BLOCK_STILL_WATER,0,63,0);
        emit_ice_faces(0,64,0);
    } else {
        if (both && reverse) emit_world_block_face(BLOCK_ICE, 0, 64, 0, below);
        emit_world_block_face(BLOCK_ICE, 0, 64, 0, !below);
        if (both && !reverse) emit_world_block_face(BLOCK_ICE, 0, 64, 0, below);
    }
    flat_direct_end();
    assert(flat_gl_cpu_mesh_install(4, cz, cx, 1, &mesh, 0, 1, g_flat_world_origin_x, g_flat_world_origin_z));
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(below ? -90 : 90, 1, 0, 0);
    glTranslatef(-0.5f, -64.5f, -0.5f);
    draw_translucent_sections_gl(&ref, 1, 1);
    unsigned char rgba[4];
    glReadPixels(16, 16, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    return rgba[0];
}

/* A rear face alone must leave the background visible through glass. */
static int sample_glass(int face, int below) {
    FlatDirectMeshBuilder mesh;
    flat_direct_begin(&mesh);
    emit_world_block_face(BLOCK_GLASS, 0, 64, 0, face);
    flat_direct_end();
    mesh.glass_icount = mesh.icount;
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    assert(flat_gl_cpu_mesh_install(4, cz, cx, 0, &mesh, 0, 1, g_flat_world_origin_x, g_flat_world_origin_z));
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(below ? -90 : 90, 1, 0, 0);
    glTranslatef(-0.5f, -64.5f, -0.5f);
    FlatRenderSectionRef ref = {cx, cz, 4, 0};
    g_flat_section_skip_pass[4][cz][cx][0] = 0;
    draw_flat_section_passes_gl_cpu(&ref, 1);
    unsigned char rgba[4];
    glReadPixels(16, 16, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    return rgba[0];
}

static void test_mesh_snapshot(void) {
    AsyncSectionMeshJob j = {0};
    j.origin_x = g_flat_world_origin_x;
    j.origin_z = g_flat_world_origin_z;
    j.cx = flat_local_chunk_x(0);
    j.cz = flat_local_chunk_z(0);
    j.sy = 4;
    for (int z = -1; z <= 1; ++z) for (int x = -1; x <= 1; ++x) {
        int cx = j.cx + x, cz = j.cz + z;
        g_flat_chunk_world_cx[cz][cx] = x;
        g_flat_chunk_world_cz[cz][cx] = z;
        g_flat_world_chunk_generated[cz][cx] = 1;
        g_flat_chunk_section_non_empty_mask[cz][cx] = 1u << 4;
    }
    for (int z = -2; z <= 17; ++z) for (int x = -2; x <= 17; ++x) {
        int pz = flat_storage_z_world(z), px = flat_storage_x_world(x);
        g_flat_meta[64][pz][px] = (unsigned char)(x + 18*z);
        g_flat_block_light[64][pz][px] = 0xf3;
    }
    flat_capture_mesh_snapshot(&j);
    for (int z = -2; z <= 17; ++z) for (int x = -2; x <= 17; ++x) {
        int i = (2 * ASYNC_SECTION_MESH_D + z + 2)*ASYNC_SECTION_MESH_W + x + 2;
        assert(j.meta[i] == (unsigned char)(x + 18*z) && j.block_light[i] == 3);
        int pz = flat_storage_z_world(z), px = flat_storage_x_world(x);
        g_flat_meta[64][pz][px] = g_flat_block_light[64][pz][px] = 0;
    }
    /* An air-only section can hold propagated light from the section below. */
    int pz=flat_storage_z_world(3), px=flat_storage_x_world(2);
    g_flat_block_light[80][pz][px]=11;
    flat_capture_mesh_snapshot(&j);
    assert(j.block_light[(18*ASYNC_SECTION_MESH_D+5)*ASYNC_SECTION_MESH_W+4]==11);
    assert(flat_get_block_light(2,80,3)==11);
    g_flat_block_light[80][pz][px]=0;
    /* A rose just above the section needs the light one cell above it. */
    g_flat_chunk_section_non_empty_mask[j.cz][j.cx] |= 1u << 5;
    flat_set_block_raw(2,80,3,BLOCK_RED_ROSE);
    g_flat_block_light[81][pz][px]=9;
    assert(entity_item_light_prepare(2.5f,80.5f,3.5f)==(9<<4));
    GLfloat tint[4];
    glGetFloatv(GL_CURRENT_COLOR,tint);
    assert(tint[0]>tint[1] && tint[1]>tint[2]);
    g_flat_block_light[81][pz][px]=0;
    entity_item_light_prepare(2.5f,80.5f,3.5f);
    glGetFloatv(GL_CURRENT_COLOR,tint);
    assert(fabsf(tint[0]-.0588f)<.0001f);
    glColor4f(1,1,1,1);
    flat_capture_mesh_snapshot(&j);
    g_async_mesh_blocks = j.blocks;
    g_async_mesh_sky_light = j.sky_light;
    g_async_mesh_block_light = j.block_light;
    g_async_mesh_x0 = g_async_mesh_z0 = -ASYNC_MESH_BORDER;
    g_async_mesh_y0 = 64 - ASYNC_MESH_BORDER;
    g_async_mesh_w = ASYNC_SECTION_MESH_W;
    g_async_mesh_h = ASYNC_SECTION_MESH_H;
    g_async_mesh_d = ASYNC_SECTION_MESH_D;
    assert(flat_get_block(2,80,3) == BLOCK_RED_ROSE);
    assert(flat_pack_sky_block_light(2,80,3,0) == 0);
    /* A submerged section has water but no visible faces. If the empty
       pass requests a mesh forever it starves everything farther away. */
    unsigned char *old_rgba = tex_terrain.rgba;
    tex_terrain.rgba = calloc(256*256, 4);
    assert(tex_terrain.rgba);
    memset(j.blocks, BLOCK_STILL_WATER, sizeof(j.blocks));
    for (int surface = 0; surface <= 2; ++surface) {
        int floor_only = surface == 2;
        if (floor_only) {
            /* Enclose every side except the void under the lowest section. */
            memset(j.blocks, BLOCK_BEDROCK, sizeof(j.blocks));
            memset(j.blocks, 0, ASYNC_MESH_BORDER * ASYNC_SECTION_MESH_D * ASYNC_SECTION_MESH_W);
            g_async_mesh_y0 = -ASYNC_MESH_BORDER;
        } else if (surface) memset(j.blocks + (ASYNC_SECTION_MESH_H - ASYNC_MESH_BORDER) *
                            ASYNC_SECTION_MESH_D * ASYNC_SECTION_MESH_W, 0,
                            ASYNC_MESH_BORDER * ASYNC_SECTION_MESH_D * ASYNC_SECTION_MESH_W);
        FlatDirectMeshBuilder solid = {0}, water = {0};
        int skip0 = -1, skip1 = -1;
        g_flat_direct_capture_only = 1;
        g_flat_direct_capture_out0 = &solid;
        g_flat_direct_capture_out1 = &water;
        g_flat_direct_capture_skip0 = &skip0;
        g_flat_direct_capture_skip1 = &skip1;
        rebuild_flat_section_mesh(floor_only ? 0 : j.sy, j.cx, j.cz);
        assert(g_flat_direct_capture_success && skip0 == !floor_only && skip1 == (surface != 1));
        assert((water.icount > 0) == (surface == 1));
        if (floor_only) assert(solid.icount == 16*16*6);
        flat_direct_free_builder(&solid);
        flat_direct_free_builder(&water);
    }
    free(tex_terrain.rgba);
    tex_terrain.rgba = old_rgba;
    async_section_mesh_clear_tls();
    flat_set_block_raw(2,80,3,0);
    puts("Wrapped mesh snapshot checks passed");
}

static void test_mesh_slide(void) {
    int ox = g_flat_world_origin_x, oz = g_flat_world_origin_z;
    flat_gl_cpu_mesh_check_origin();
    int n = FLAT_RENDER_CHUNKS;
    for (int pass = 0; pass < 2; ++pass) {
        for (int z = 0; z < n; ++z) for (int x = 0; x < n; ++x) {
            FlatGLCpuMesh *m = flat_local_mesh(3,z,x,pass);
            m->valid = 1;
            m->version = 1 + x + n * (z + n * pass);
        }
    }
    g_flat_world_origin_x += 16;
    g_flat_world_origin_z -= 16;
    flat_gl_cpu_mesh_check_origin();
    for (int pass = 0; pass < 2; ++pass) {
        for (int z = 0; z < n; ++z) for (int x = 0; x < n; ++x) {
            FlatGLCpuMesh *m = flat_local_mesh(3,z,x,pass);
            if (!z || x == n-1) assert(!m->valid);
            else assert(m->valid && m->version == (unsigned)(2 + x + n * (z-1 + n * pass)));
        }
    }
    assert(g_flat_retired_count == 2*(2*n-1));
    flat_drain_retired_meshes(1);
    assert(g_flat_retired_count == 2*(2*n-1)-1);
    g_flat_world_origin_x = ox; g_flat_world_origin_z = oz;
    flat_gl_cpu_mesh_check_origin();
    flat_cpu_mesh_free_all();
    assert(!g_flat_retired_count);
    puts("Mesh window slide and deferred release checks passed");
}

static void test_placement_pixels(void) {
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    FlatRenderSectionRef ref = {cx,cz,4,0};
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-.6,.6,-.6,.6,-2,2);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glTranslatef(-.5f,-64.5f,-.5f);
    glClearColor(1,0,1,1);
    glDisable(GL_FOG);
    glShadeModel(GL_FLAT);
    for (int sticky=0;sticky<2;sticky++) for (int damage=0;damage<16;damage++) {
        int id=sticky ? BLOCK_STICKY_PISTON : BLOCK_PISTON;
        assert(render_item_as_block_id(id));
        FlatDirectMeshBuilder held;
        flat_direct_begin(&held);
        draw_block_item_model_with_meta(id,damage,-.5f,-.5f,-.5f,-1);
        flat_direct_end();
        assert(held.vcount==24);
        for (int f=0;f<6;f++) {
            int tile=f==0 ? 109 : f==1 ? (sticky ? 106 : 107) : 108;
            float u0,v0,u1,v1;
            terrain_tile_uv_subrect(tile,0,0,1,1,&u0,&v0,&u1,&v1);
            for (int i=4*f;i<4*f+4;i++) {
                assert(fabsf(held.v[i].u-u0)<.0001f || fabsf(held.v[i].u-u1)<.0001f);
                float v=f<2 ? (i%4<2 ? v0 : v1) : (held.v[i].y>0 ? v0 : v1);
                assert(fabsf(held.v[i].v-v)<.0001f);
            }
        }
        flat_direct_free_builder(&held);
    }
    puts("Held piston and sticky piston face checks passed");
    FlatDirectMeshBuilder cane;
    flat_direct_begin(&cane);
    emit_cross_plant_block(BLOCK_REEDS,0,64,0);
    flat_direct_end();
    assert(cane.vcount==8);
    for (unsigned i=0;i<cane.vcount;i++) {
        PexVertex v=cane.v[i];
        assert(fabsf(fabsf(v.x-.5f)-.45f)<.0001f && fabsf(fabsf(v.z-.5f)-.45f)<.0001f);
        assert((v.color&255)==((v.color>>8)&255) && (v.color&255)==((v.color>>16)&255));
    }
    flat_direct_free_builder(&cane);
    const int states[][2] = {
        {BLOCK_CACTUS,15}, {BLOCK_TRAPDOOR,0}, {BLOCK_TRAPDOOR,4}, {BLOCK_TRAPDOOR,5},
        {BLOCK_TRAPDOOR,6}, {BLOCK_TRAPDOOR,7},
        {BLOCK_STONE,0}, {BLOCK_PLANKS,BLOCK_META_WOOD_BIRCH}, {BLOCK_GRASS,0}, {BLOCK_GLASS,0},
        {BLOCK_SLAB,11}, {BLOCK_DOUBLE_SLAB,3}, {BLOCK_WOOD_STAIRS,5}, {BLOCK_JACK_O_LANTERN,0},
        {BLOCK_FURNACE,3}, {BLOCK_FURNACE,2}, {BLOCK_FURNACE_LIT,4}, {BLOCK_FURNACE_LIT,5},
        {BLOCK_DISPENSER,3}, {BLOCK_SIGN_POST,2}, {BLOCK_WALL_SIGN,4},
        {BLOCK_PISTON,0}, {BLOCK_PISTON,1}, {BLOCK_PISTON,2},
        {BLOCK_PISTON,3}, {BLOCK_PISTON,4}, {BLOCK_PISTON,5},
        {BLOCK_STICKY_PISTON,8}, {BLOCK_STICKY_PISTON,9}, {BLOCK_STICKY_PISTON,10},
        {BLOCK_STICKY_PISTON,11}, {BLOCK_STICKY_PISTON,12}, {BLOCK_STICKY_PISTON,13},
        {BLOCK_PISTON_EXTENSION,0}, {BLOCK_PISTON_EXTENSION,1}, {BLOCK_PISTON_EXTENSION,2},
        {BLOCK_PISTON_EXTENSION,3}, {BLOCK_PISTON_EXTENSION,4}, {BLOCK_PISTON_EXTENSION,5},
        {BLOCK_BED,0}, {BLOCK_BED,8}, {BLOCK_BED,1}, {BLOCK_BED,9},
        {BLOCK_BED,2}, {BLOCK_BED,10}, {BLOCK_BED,3}, {BLOCK_BED,11}
    };
    for (int j = 0; j < ARRAY_COUNT(states); ++j) {
        int id = states[j][0];
        flat_set_block_raw(0,64,0,id);
        flat_set_meta_raw(0,64,0,states[j][1]);
        if (id==BLOCK_FURNACE || id==BLOCK_FURNACE_LIT) {
            for (int z=cz-1;z<=cz+1;++z) for (int x=cx-1;x<=cx+1;++x)
                g_flat_chunk_section_non_empty_mask[z][x] |= 1u<<3;
            for (int y=63;y<=65;++y) for (int x=-1;x<=1;++x) for (int z=-1;z<=1;++z)
                g_flat_block_light[y][flat_storage_z_world(z)][flat_storage_x_world(x)]=(x||z||y!=64)?14:0;
        }
        g_flat_section_dirty[4][cz][cx] = 1;
        flat_note_visual_edit_block(0,64,0,id);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        draw_flat_visual_edit_overlays();
        unsigned char preview[4096], final[4096];
        glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,preview);
        FlatDirectMeshBuilder mesh;
        flat_direct_begin(&mesh);
        if (id==BLOCK_TRAPDOOR) assert(emit_section_one_sided_cutouts(0,0,64,64,0,0));
        else if (block_uses_special_model(id)) draw_special_block_model(id,0,64,0);
        else for (int face=0; face<6; ++face) emit_world_block_face(id,0,64,0,face);
        if (id==BLOCK_CACTUS) {
            assert(mesh.vcount==24);
            for (int i=0;i<24;i++) {
                int f=i/4;
                PexVertex v=mesh.v[i];
                float u0,v0,u1,v1;
                terrain_tile_uv(f==0 ? 71 : f==1 ? 69 : 70,&u0,&v0,&u1,&v1);
                assert(v.u==u0 || v.u==u1);
                assert(v.v==v0 || v.v==v1);
                if (f>=2) assert((f<4 ? v.z : v.x)==(f%2 ? .9375f : .0625f));
            }
        }
        if (id==BLOCK_FURNACE || id==BLOCK_FURNACE_LIT) {
            assert(mesh.vcount==24);
            for (int i=0;i<24;i++) {
                assert(((mesh.v[i].light>>4)&15)==14);
                int face=i/4;
                int tile=face<2 ? 62 : face!=states[j][1] ? 45 : id==BLOCK_FURNACE ? 44 : 61;
                float u0,v0,u1,v1;
                terrain_tile_uv(tile,&u0,&v0,&u1,&v1);
                assert(fabsf(mesh.v[i].u-u0)<.0001f || fabsf(mesh.v[i].u-u1)<.0001f);
                assert(fabsf(mesh.v[i].v-v0)<.0001f || fabsf(mesh.v[i].v-v1)<.0001f);
            }
        }
        if (piston_base(id) || id==BLOCK_PISTON_EXTENSION) {
            assert(mesh.vcount==(id==BLOCK_PISTON_EXTENSION ? 40 : 24));
            int d=states[j][1]&7;
            for (int face=0;face<6;face++) {
                if ((face>>1)==(d>>1)) continue;
                for (int i=4*face;i<4*face+4;i++) for (int k=4*face;k<4*face+4;k++) {
                    float advance=(mesh.v[i].x-mesh.v[k].x)*piston_dx[d]+
                                  (mesh.v[i].y-mesh.v[k].y)*piston_dy[d]+
                                  (mesh.v[i].z-mesh.v[k].z)*piston_dz[d];
                    if (advance>0) assert(mesh.v[i].v<mesh.v[k].v);
                }
            }
        }
        if (id == BLOCK_SLAB) {
            for (unsigned k=0; k<mesh.vcount; ++k) assert(mesh.v[k].y >= 64.5f);
        }
        if (id == BLOCK_WOOD_STAIRS) {
            assert(mesh.vcount == 48);
            for (unsigned k=0; k<24; ++k) assert(mesh.v[k].y >= 64.5f);
        }
        if (id == BLOCK_BED) {
            assert(mesh.vcount == 20);
            int dir=states[j][1]&3, panels=0;
            for (unsigned k=4; k<mesh.vcount; k+=4) {
                float lo=1, hi=-1;
                for (unsigned i=k;i<k+4;++i) {
                    float d=mesh.v[i].x*bed_dx[dir]+mesh.v[i].z*bed_dz[dir];
                    if (d<lo) lo=d;
                    if (d>hi) hi=d;
                }
                if (hi==lo) continue;
                ++panels;
                for (unsigned i=k;i<k+4;++i) for (unsigned n=k;n<k+4;++n) {
                    float along=(mesh.v[i].x-mesh.v[n].x)*bed_dx[dir]+
                                (mesh.v[i].z-mesh.v[n].z)*bed_dz[dir];
                    if (along>0) assert(mesh.v[i].u>mesh.v[n].u);
                }
            }
            assert(panels==3);
        }
        flat_direct_end();
        if (id == BLOCK_GLASS || id == BLOCK_TRAPDOOR) mesh.glass_icount = mesh.icount;
        assert(flat_gl_cpu_mesh_install(4,cz,cx,0,&mesh,0,1,g_flat_world_origin_x,g_flat_world_origin_z));
        FlatGLCpuMesh *installed = flat_local_mesh(4,cz,cx,0);
        if (flat_gl_vbo_supported()) {
            assert(installed->vbo_uploaded && !installed->lit_v && !installed->vbo_shader_mode);
            GLint bytes = 0;
            g_flat_glBindBuffer(GL_ARRAY_BUFFER, installed->vbo);
            PFNGLGETBUFFERPARAMETERIVPROC get_size =
                (PFNGLGETBUFFERPARAMETERIVPROC)SDL_GL_GetProcAddress("glGetBufferParameteriv");
            assert(get_size);
            get_size(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &bytes);
            assert(bytes == installed->vcount * sizeof(FlatLitVertex));
            g_flat_glBindBuffer(GL_ARRAY_BUFFER, 0);
        }
        g_flat_section_valid[4][cz][cx] = 1;
        g_flat_section_dirty[4][cz][cx] = g_flat_section_skip_pass[4][cz][cx][0] = 0;
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        draw_flat_section_passes_gl_cpu(&ref,1);
        glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,final);
        int changed=0, visible=0;
        for (int k=0;k<4096;k+=4) {
            if (memcmp(preview+k,final+k,4)) ++changed;
            if (final[k]!=255 || final[k+1]!=0 || final[k+2]!=255) ++visible;
        }
        fprintf(stderr,"Placement id %d visible pixels %d differences %d\n",id,visible,changed);
        assert(visible && !changed);
    }
}

int main(void) {
    assert(SDL_Init(SDL_INIT_VIDEO) == 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_Window *window = SDL_CreateWindow("Ice test", 0, 0, 32, 32, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    assert(window);
    SDL_GLContext context = SDL_GL_CreateContext(window);
    assert(context);
    test_mesh_slide();
    /* Keep the same lighting for both draws in each pixel comparison. */
    flat_begin_persistent_edit();
    test_mesh_snapshot();
    glViewport(0, 0, 32, 32);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -2, 2);
    glGenTextures(1, &tex_terrain.id);
    glBindTexture(GL_TEXTURE_2D, tex_terrain.id);
    const unsigned char pixel[] = {255,255,255,128};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    tex_terrain.w = tex_terrain.h = 256;
    for (int held=0;held<2;held++) {
        FlatDirectMeshBuilder item;
        flat_direct_begin(&item);
        if (held) draw_block_item_model_with_meta(BLOCK_TRAPDOOR,7,-.5f,-.5f,-.5f,0xf000f0);
        else draw_inventory_block_model(BLOCK_TRAPDOOR,0);
        flat_direct_end();
        assert(item.vcount==24);
        int upper=0;
        for (unsigned i=0;i<item.vcount;i++) {
            assert(fabsf(item.v[i].y)==3.f/32);
            upper+=item.v[i].y>0;
        }
        assert(upper==12);
        flat_direct_free_builder(&item);
    }
    g_world_time = 6000;
    for (int below = 0; below <= 1; ++below) {
        int single = sample_ice(below, 0, 0);
        int front_first = sample_ice(below, 1, 0);
        int back_first = sample_ice(below, 1, 1);
        fprintf(stderr, "Ice from %s, single %d, front first %d, back first %d\n",
                below ? "below" : "above", single, front_first, back_first);
        assert(single > 0 && single == front_first && single == back_first);
    }
    flat_set_block_raw(0,64,0,BLOCK_ICE);
    flat_set_fluid(0,63,0,BLOCK_STILL_WATER,0);
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    for (int fancy = 0; fancy <= 1; ++fancy) {
        for (int smooth = 0; smooth <= 1; ++smooth) {
            g_opts.fancy_graphics = fancy;
            g_opts.sf_ao_level = (float)smooth;
            int lake = sample_ice(0, 2, 0);
            assert(lake > 0 && lake == sample_ice(0, 0, 0));
        }
    }
    flat_set_block_raw(0,64,0,0);
    flat_set_block_raw(0,63,0,0);
    g_opts.fancy_graphics = 0;
    g_opts.sf_ao_level = 0;
    puts("Ice over water passed with Fast/Fancy and smooth lighting on/off");
    for (int below = 0; below <= 1; ++below) {
        int front = sample_glass(!below, below);
        int back = sample_glass(below, below);
        fprintf(stderr, "Glass from %s, front %d, back %d\n", below ? "below" : "above", front, back);
        assert(front > 0 && back == 0);
    }
    /* Read the depth buffer, since blending alone hides the defect until
       a translucent surface is drawn behind a sprite. */
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDepthMask(GL_TRUE);
    glGenTextures(1,&tex_items.id);
    glBindTexture(GL_TEXTURE_2D,tex_items.id);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    g_projectiles[0] = (FlatProjectile){.active=1,.type=FLAT_PROJECTILE_PEARL};
    for (int opaque=0; opaque<2; ++opaque) {
        unsigned char sprite[] = {255,255,255,opaque ? 255 : 0};
        glBindTexture(GL_TEXTURE_2D,tex_items.id);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,sprite);
        glClear(GL_DEPTH_BUFFER_BIT);
        draw_projectiles(0);
        float depth;
        glReadPixels(16,16,1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&depth);
        assert(opaque ? depth<0.99f : depth==1.f);
    }
    puts("Projectile depth checks passed");
    const char *assets = getenv("PEX_TEST_ASSETS");
    if (assets) {
        snprintf(g_mc_dir, sizeof(g_mc_dir), "%s", assets);
        snprintf(g_texpack_dir, sizeof(g_texpack_dir), "%s/texturepacks", assets);
        snprintf(g_opts.username,sizeof(g_opts.username),"RollTest");
        assert(try_release_texture(&tex_font,"font/default.png",0));
        assert(try_release_texture(&tex_runes,"font/alternate.png",0));
        assert(try_release_texture(&tex_table_book,"item/book.png",0));
        init_font_widths();
        assert(rune_widths[0]>1);
        end_roll_file("title/win.txt");
        int poem=end_roll.count,personalized=0,hidden=0;
        for (int i=0;i<poem;i++) {
            const char *line=end_roll.text+end_roll.offset[i];
            assert(!strstr(line,"PLAYERNAME"));
            if (strstr(line,"RollTest")) personalized=1;
            assert(!strstr(line,"§f§k§a§b"));
            if (strstr(line,"§kXXX")) hidden++;
            assert(text_width(line)<=274);
        }
        assert(personalized && hidden);
        end_roll_file("title/credits.txt");
        assert(end_roll.count>poem && end_roll.count<ARRAY_COUNT(end_roll.offset));
        int before=g_screen,dim=g_current_dimension;
        g_screen=SCREEN_END_ROLL;
        g_current_dimension=PEX_DIM_END;
        end_roll_started=now_seconds()-100000;
        draw_end_roll();
        assert(g_dimension_request==TRAVEL_HOME);
        g_dimension_request=0;
        g_current_dimension=dim;
        g_screen=before;
        puts("End text, player name and automatic return passed");
        assert(try_release_texture(&tex_end_sky,"misc/tunnel.png",1));
        assert(try_release_texture(&tex_end_crystal,"mob/enderdragon/crystal.png",0));
        assert(try_release_texture(&tex_terrain,"terrain.png",1));
        assert(try_release_texture(&tex_items,"gui/items.png",0));
        Texture dial={0};
        assert(try_release_texture(&dial,"misc/dial.png",0));
        take_clock_dial(&dial);
        assert(clock_dial_ready && tex_items.w==256 && tex_items.h==256);
        unsigned char day[1024], night[1024], needle[1024];
        glBindTexture(GL_TEXTURE_2D,tex_items.id);
        draw_instrument_tile(ITEM_CLOCK,0,day,16);
        draw_instrument_tile(ITEM_CLOCK,M_PI,night,16);
        assert(memcmp(day,night,sizeof(day))!=0);
        draw_instrument_tile(ITEM_COMPASS,0,needle,16);
        assert(needle[4*(9*16+8)]==255 && needle[4*(9*16+8)+1]==20);
        draw_instrument_tile(ITEM_COMPASS,M_PI/2,needle,16);
        assert(needle[4*(7*16+13)]==255 && needle[4*(7*16+13)+1]==20);
        unsigned char *atlas=malloc(256*256*4);
        assert(atlas);
        glGetTexImage(GL_TEXTURE_2D,0,GL_RGBA,GL_UNSIGNED_BYTE,atlas);
        int masked=0;
        for (int i=0;i<256*256;i++) {
            int tile=(i/4096)*16+(i%256)/16;
            unsigned char *base=tex_items.rgba+4*i, *gpu=atlas+4*i;
            if (tile!=70 && tile!=54) assert(!memcmp(base,gpu,4));
            if (tile==70 && base[0] && base[0]==base[2] && !base[1]) {
                masked++;
                assert(memcmp(base,gpu,4));
            }
        }
        assert(masked>0);
        long long old_time=g_world_time;
        int old_ticks=g_ingame_ticks;
        g_world_time=5999;
        update_item_instruments();
        glGetTexImage(GL_TEXTURE_2D,0,GL_RGBA,GL_UNSIGNED_BYTE,atlas);
        for (int y=0;y<16;y++)
            assert(!memcmp(atlas+4*((64+y)*256+96),day+64*y,64));
        g_world_time=17999;
        for (int i=0;i<120;i++) {
            g_ingame_ticks++;
            update_item_instruments();
        }
        glGetTexImage(GL_TEXTURE_2D,0,GL_RGBA,GL_UNSIGNED_BYTE,atlas);
        for (int y=0;y<16;y++)
            assert(!memcmp(atlas+4*((64+y)*256+96),night+64*y,64));
        g_world_time=old_time;
        g_ingame_ticks=old_ticks;
        free(atlas);
        puts("Clock mask, day/night, compass rotation and adjacent atlas cells passed");
        test_placement_pixels();
        /* Undo the hand position and rotations to look straight down onto the
           mirrored trapdoor. Near and far faces differ only in depth. */
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-.5,.5,-.5,.5,-1,1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glRotatef(90,1,0,0);
        glScalef(8.f/3,8.f/3,8.f/3);
        glRotatef(-45,0,1,0);
        glRotatef(-20,1,0,0);
        glTranslatef(6.f/16,-12.f/16,4.f/16);
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        draw_biped_held_item_125(BLOCK_TRAPDOOR,1,0,0,64,0,0,0,0,0);
        float slab[32*32];
        glReadPixels(0,0,32,32,GL_DEPTH_COMPONENT,GL_FLOAT,slab);
        int solid=0;
        for (int i=0;i<32*32;i++) if (slab[i]<1) {
            assert(fabsf(slab[i]-(.5f-3.f/64))<.001f);
            solid++;
        }
        assert(solid>0 && solid<32*32);
        puts("Third-person trapdoor outward face and cutouts passed");
        /* Two ticks of translation, sampled halfway through each frame.
           The destination must be absent from static section geometry. */
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0,2,64,65,-2,2);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        flat_set_block_raw(0,64,0,0);
        piston_move(1,64,0,BLOCK_WOOL,12,5,1,0);
        for (int age=0;age<=2;age++) {
            piston_moves[0].age=age;
            glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
            draw_special_block_model(BLOCK_PISTON_MOVING,1,64,0);
            draw_piston_motion(.5f);
            float row[32];
            glReadPixels(0,16,32,1,GL_DEPTH_COMPONENT,GL_FLOAT,row);
            int start=age ? age*8-4 : 0;
            for (int k=0;k<32;k++) assert((row[k]<1)==(k>=start && k<start+16));
        }
        piston_count=0;
        flat_set_block_raw(1,64,0,0);
        puts("Interpolated piston motion depth checks passed");
        g_current_dimension = PEX_DIM_END;
        g_render_w = g_render_h = 32;
        g_opts.fov = 70;
        glClearColor(1,0,0,1);
        glClear(GL_COLOR_BUFFER_BIT);
        draw_sky_only();
        draw_source_clouds();
        unsigned char sky[32*32*4];
        glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,sky);
        for (int i=0;i<32*32;++i) assert(sky[i*4]<30 && sky[i*4+1]<30 && sky[i*4+2]<30);
        update_liquid_texture_animation();
        for (int tile=31; tile<=47; tile+=16) {
            int visible=0, edges=0;
            for (int y=0;y<16;++y) for (int x=0;x<16;++x) {
                unsigned char *pixel = tex_terrain.rgba + 4*((tile/16*16+y)*256+240+x);
                if (x && pixel[3]!=pixel[-1]) ++edges;
                if (pixel[3]) { assert(pixel[1]>0); ++visible; }
            }
            assert(visible>0 && visible<256 && edges>=8);
        }
        glClearColor(0,0,0,1);
        glDisable(GL_CULL_FACE);
        g_player_fire_ticks = 30;
        for (int dead=0; dead<=1; ++dead) {
            g_player_dead = dead;
            glClear(GL_COLOR_BUFFER_BIT);
            draw_player_fire_overlay_125();
            glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,sky);
            int lit = 0;
            for (int i=0; i<32*32; ++i) {
                if (i>=30*32 || dead) assert(!sky[4*i]);
                if (i<8*32 && sky[4*i]) ++lit;
            }
            assert(dead || lit>0);
        }
        /* A wall must hide the scene even if fire left blending enabled. */
        g_player_dead=g_player_fire_ticks=0;
        g_player_x=g_player_z=8.5f; g_player_y=80.62f;
        flat_set_block_raw(8,80,8,BLOCK_STONE);
        unsigned char wall[2][32*32*4];
        for (int bg=0;bg<2;bg++) {
            glClearColor(bg,1-bg,0,1);
            glClear(GL_COLOR_BUFFER_BIT);
            glEnable(GL_BLEND);
            draw_in_block_overlay();
            glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,wall[bg]);
        }
        assert(!memcmp(wall[0],wall[1],sizeof(wall[0])));
        int brightest=0;
        for (int i=0;i<32*32;i++) {
            int red=wall[0][i*4];
            if (red>brightest) brightest=red;
        }
        assert(brightest>0 && brightest<=26);
        /* Packing CTM sheets beside terrain must not change the Java
           overlay crop. Compare the same obsidian view at both sizes. */
        flat_set_block_raw(8,80,8,BLOCK_OBSIDIAN);
        assert(player_wall_texture_block()==BLOCK_OBSIDIAN);
        draw_in_block_overlay();
        glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,wall[0]);
        Texture original=tex_terrain;
        tex_terrain=(Texture){0};
        unsigned char *packed=calloc(512*512,4);
        assert(packed && original.w==256 && original.h==256);
        for (int row=0;row<256;row++)
            memcpy(packed+row*512*4,original.rgba+row*256*4,256*4);
        stivufine_terrain_cells_per_row=2;
        assert(upload_rgba_texture(&tex_terrain,512,512,packed,1));
        draw_in_block_overlay();
        glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,wall[1]);
        assert(!memcmp(wall[0],wall[1],sizeof(wall[0])));
        free_texture(&tex_terrain);
        tex_terrain=original;
        stivufine_terrain_cells_per_row=1;
        puts("Obsidian overlay matches with and without connected textures");
        flat_set_block_raw(8,80,8,BLOCK_GLASS);
        assert(!player_wall_texture_block());
        flat_set_block_raw(8,80,8,0);
        glClearColor(0,0,0,1);
        puts("Inside stone completely occludes both scene colors at 10% brightness");
        assert(try_release_texture(&tex_chest_entity,"item/chest.png",0));
        assert(try_release_texture(&tex_large_chest_entity,"item/largechest.png",0));
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1,1,-1,1,-2,2);
        glMatrixMode(GL_MODELVIEW);
        g_current_dimension=0;
        assert(try_release_texture(&tex_boat,"item/boat.png",0));
        glLoadIdentity();
        glRotatef(90,1,0,0);
        glBindTexture(GL_TEXTURE_2D,tex_boat.id);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        draw_vehicle_boat_model();
        float hull[32];
        glReadPixels(0,16,32,1,GL_DEPTH_COMPONENT,GL_FLOAT,hull);
        /* The rim and inner floor are three model pixels above and
           below center in the four-block orthographic depth range. */
        assert(hull[2]==1.f && fabsf(hull[5]-(.5f-3.f/64))<.0001f);
        assert(fabsf(hull[16]-(.5f+3.f/64))<.0001f);
        glLoadIdentity();
        glTranslatef(-8.5f,-130.5f,-8.5f);
        g_falling_blocks[0]=(FlatFallingBlock){.active=1,.block_id=BLOCK_SAND,.x=8.5f,.y=130.5f,.z=8.5f};
        g_dig_particles[0]=(DigParticle){.active=1,.kind=PARTICLE_DIG,.tile=18,.scale=4,
            .x=8.5f,.y=130.5f,.z=8.5f,.r=.6f,.g=.6f,.b=.6f};
        for (int debris=0;debris<=1;++debris) {
            unsigned char rgb[2][4];
            for (int night=0;night<=1;++night) {
                g_world_time=night ? 18000 : 6000;
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                if (debris) draw_dig_particles(1);
                else draw_falling_blocks(1);
                glReadPixels(16,16,1,1,GL_RGBA,GL_UNSIGNED_BYTE,rgb[night]);
            }
            fprintf(stderr,"%s red channel, day %d night %d\n",debris ? "Debris" : "Sand",rgb[0][0],rgb[1][0]);
            assert(rgb[0][0]>rgb[1][0] && rgb[1][0]>0);
        }
        g_world_time=old_time;
        g_falling_blocks[0]=(FlatFallingBlock){0};
        g_dig_particles[0]=(DigParticle){0};
        puts("Boat hull and day/night lighting for falling sand and debris passed");
        for (int south=0; south<=1; ++south) {
            chest_clear_all_tiles();
            flat_set_block(4,64,4,BLOCK_CHEST);
            flat_set_block(5-south,64,4+south,BLOCK_CHEST);
            assert(chest_alloc_tile(4,64,4)>=0);
            assert(chest_alloc_tile(5-south,64,4+south)>=0);
            for (int half=0; half<=1; ++half) {
                int x = 4 + half*(1-south), z = 4 + half*south;
                BlockBounds border = block_overlay_bounds(BLOCK_CHEST,x,64,z,1);
                assert(border.x0==4.0625f && border.z0==4.0625f && border.y0==64);
                assert(border.x1==5.9375f-south && border.z1==4.9375f+south && border.y1==64.875f);
                BlockBounds crack = block_overlay_bounds(BLOCK_CHEST,x,64,z,0);
                assert(crack.x0>=x && crack.x1<=x+1 && crack.z0>=z && crack.z1<=z+1);
            }
            for (int reverse=0; reverse<=1; ++reverse) {
                int facing=(south ? 5 : 3)-reverse;
                flat_set_meta_raw(4,64,4,facing);
                flat_set_meta_raw(5-south,64,4+south,facing);
                glLoadIdentity();
                glRotatef(180.f*reverse-90.f*south,0,1,0);
                glTranslatef(-5.f+.5f*south,-64.5f,-4.5f-.5f*south);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                draw_world_chests();
                float depth[32];
                glReadPixels(0,16,32,1,GL_DEPTH_COMPONENT,GL_FLOAT,depth);
                for (int x=1;x<31;++x) {
                    float expected = (x==15 || x==16) ? .375f : .390625f;
                    assert(fabsf(depth[x]-expected)<.001f);
                }
            }
            flat_set_block(5-south,64,4+south,0);
            BlockBounds single = block_overlay_bounds(BLOCK_CHEST,4,64,4,1);
            assert(single.x0==4.0625f && single.x1==4.9375f && single.z0==4.0625f &&
                   single.z1==4.9375f && single.y1==64.875f);
        }
        for (int face=2;face<=5;face++) {
            const float camera[]={180,0,90,-90};
            flat_set_meta_raw(4,64,4,face);
            glLoadIdentity();
            glRotatef(camera[face-2],0,1,0);
            glTranslatef(-4.5f,-64.5f,-4.5f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            draw_world_chests();
            float latch;
            glReadPixels(16,16,1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&latch);
            assert(fabsf(latch-.375f)<.001f);
        }
        puts("Fire overlay and double chest depth checks passed");
        puts("End sky and animated fire checks passed");
        /* Compare the two letters against the unmodified title atlas. */
        assert(try_release_texture(&tex_title_logo,"title/mclogo.png",0));
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glEnable(GL_TEXTURE_2D);
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(99,155,74,30,-1,1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        g_gui_w=274;
        unsigned char logo[3][4096];
        for (int j=0;j<3;j++) {
            glClear(GL_COLOR_BUFFER_BIT);
            if (!j) draw_textured_modal_rect(&tex_title_logo,0,30,0,0,155,44,0xFFFFFF);
            else {
                g_title_minceraft=j-1;
                draw_release_minecraft_logo();
            }
            glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,logo[j]);
        }
        assert(!memcmp(logo[0],logo[1],4096) && memcmp(logo[0],logo[2],4096));
        puts("Normal and rare title lettering passed");

        /* 854x480 at GUI scale 2 leaves 140 pixels for 36-pixel slots.
           The fourth slot starts at 144 and must survive the lower fade. */
        assert(try_release_texture(&tex_bg,"gui/background.png",1));
        g_gui_w=427; g_gui_h=240;
        g_screen=SCREEN_WORLD_SELECT;
        g_world_save_count=11;
        g_selected_world_index=3;
        g_world_save_scroll=0;
        clear_buttons();
        world_save_buttons();
        assert(world_save_row_y(3)==144 && world_save_list_bottom()==176);
        assert(g_buttons[3].id==WORLD_ROW_BUTTON_BASE+3);
        assert(button_hover(&g_buttons[3],213,175) && !button_hover(&g_buttons[3],213,177));
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(100,132,180,148,-1,1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glClear(GL_COLOR_BUFFER_BIT);
        draw_world_slot_rows();
        unsigned char border[4];
        glReadPixels(3,20,1,1,GL_RGBA,GL_UNSIGNED_BYTE,border);
        assert(border[0]==128 && border[1]==128 && border[2]==128);
        world_save_scroll_by(1);
        assert(g_world_save_scroll==18 && world_save_row_y(0)==18);
        assert(g_buttons[0].y==32 && g_buttons[0].h==22);
        assert(g_buttons[4].id==WORLD_ROW_BUTTON_BASE+4 && g_buttons[4].y==162);
        world_save_mouse_down(213,100);
        world_save_drag_scroll(-7);
        assert(g_world_save_scroll==25);
        world_save_mouse_up();
        world_save_mouse_down(337,50);
        world_save_drag_scroll(144-world_save_thumb_height());
        assert(g_world_save_scroll==256 && world_save_row_y(10)==140);
        world_save_mouse_up();
        world_save_select_index(0);
        assert(g_world_save_scroll==0);
        world_save_select_index(10);
        assert(g_world_save_scroll==256);
        g_world_save_count=2;
        clamp_world_save_scroll();
        assert(g_world_save_scroll==-34 && world_save_row_y(0)==70);
        puts("World list fourth row, clipped hits, wheel, dragging and centering passed");
    }
    /* Read the last batch of unexplored pixels with the normal GUI cutoff. */
    g_render_w=g_render_h=32;
    g_gui_w=g_gui_h=128;
    g_gui_w_d=g_gui_h_d=128;
    setup_gui_projection();
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(96,128,128,96,1000,3000);
    glMatrixMode(GL_MODELVIEW);
    g_third_person_view=g_selected_hotbar_slot=0;
    g_inventory[0]=make_stack(ITEM_MAP,1,0);
    g_map_data[0]=(PexMapData){.active=1,.scale=3};
    draw_map_sheet(&g_inventory[0],1,1,1);
    unsigned char checkers[8];
    glReadPixels(0,0,2,1,GL_RGBA,GL_UNSIGNED_BYTE,checkers);
    assert(checkers[0]<checkers[4] && checkers[4]<224 && checkers[0]>195);
    assert(glIsEnabled(GL_ALPHA_TEST) && glIsEnabled(GL_TEXTURE_2D));
    memset(g_map_data[0].colors,34,sizeof(g_map_data[0].colors));
    draw_map_sheet(&g_inventory[0],.25f,.5f,.75f);
    glReadPixels(0,0,1,1,GL_RGBA,GL_UNSIGNED_BYTE,checkers);
    assert(checkers[0]==64 && checkers[1]==128 && checkers[2]==191);
    puts("Held map checkerboard, colored lighting and GUI alpha cutoff passed");
    if (assets) {
        assert(try_release_texture(&tex_map_bg,"misc/mapbg.png",0));
        Texture skin={0};
        assert(try_release_texture(&skin,"mob/char.png",0));
        setup_player_projection(1);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        for (int down=0;down<2;down++) {
            g_player_render_frame.pitch=g_player_render_frame.prev_pitch=down*90;
            glClear(GL_DEPTH_BUFFER_BIT);
            draw_map_in_hands(g_inventory,&skin,0,1,0);
            float center;
            glReadPixels(16,16,1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&center);
            assert(down ? center<1 : center==1);
        }
        g_gui_scale=1;
        /* Offset the centered 320x240 viewport to sample the book in our 32x32 buffer. */
        g_gui_w=140; g_gui_h=32-2*(28+25);
        setup_gui_projection();
        g_enchant.open=g_enchant.open_prev=1;
        draw_enchant_book(16,10);
        float depth[32*32];
        glReadPixels(0,0,32,32,GL_DEPTH_COMPONENT,GL_FLOAT,depth);
        int pixels=0;
        for (int i=0;i<32*32;i++) pixels+=depth[i]<1;
        assert(pixels>100 && !glIsEnabled(GL_DEPTH_TEST));
        puts("Map view pitch and enchantment book depth passed");
    }
    g_render_w=529; g_render_h=213;
    assert(release_panorama_target_size()==213);
    g_render_w=150; g_render_h=400;
    assert(release_panorama_target_size()==150);
    g_render_w=854; g_render_h=480;
    assert(release_panorama_target_size()==256);
    /* A uniform cube must fill even the outer columns after all eight
       feedback copies on our tiny framebuffer. */
    g_render_w=g_render_h=32;
    setup_scale();
    unsigned char solid[4]={70,140,210,255}, pixels[32*32*4];
    for (int i=0;i<6;i++) {
        glGenTextures(1,&tex_panorama[i].id);
        glBindTexture(GL_TEXTURE_2D,tex_panorama[i].id);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1,1,0,GL_RGBA,GL_UNSIGNED_BYTE,solid);
    }
    glClearColor(0,0,0,1);
    draw_release_skybox(0);
    glReadPixels(0,0,32,32,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    for (int i=0;i<32*32;i++) for (int c=0;c<3;c++)
        assert(abs(pixels[i*4+c]-solid[c])<=2);
    puts("Small-window panorama edge coverage passed");
    /* Do not let the light worker relight the jack-o-lantern between
       preview and final mesh readbacks. */
    flat_end_persistent_edit();
    flat_lighting_worker_shutdown();
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
