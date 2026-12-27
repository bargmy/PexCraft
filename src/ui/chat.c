/* Offsets are UTF-8 byte boundaries. Java's field limit counts UTF-16 units. */
static int chat_step(int i, int dir) {
    if (dir > 0) {
        const unsigned char *p = (const unsigned char *)g_chat_input;
        return (int)(pex_utf8_next_ptr(p+i) - p);
    }
    if (i) do { --i; } while (i && (g_chat_input[i] & 0xc0) == 0x80);
    return i;
}

static int chat_word(int i, int dir) {
    if (dir < 0) {
        while (i && g_chat_input[i-1]==' ') --i;
        while (i && g_chat_input[i-1]!=' ') --i;
    } else {
        while (g_chat_input[i] && g_chat_input[i]!=' ') ++i;
        while (g_chat_input[i]==' ') ++i;
    }
    return i;
}

static int chat_units(const char *s) {
    int units = 0;
    for (const unsigned char *p=(const unsigned char *)s; *p; p=pex_utf8_next_ptr(p))
        units += pex_utf8_peek_cp(p)>65535 ? 2 : 1;
    return units;
}

static void chat_select(int pos, int shift) {
    chat_edit.view = 0;
    chat_edit.caret = pos;
    if (!shift) chat_edit.anchor = pos;
    chat_edit.cycle = 0;
}

static void chat_replace(const char *s) {
    if (chat_edit.link[0]) return;
    int a=chat_edit.anchor, b=chat_edit.caret;
    if (a>b) { int tmp=a; a=b; b=tmp; }
    char result[CHAT_INPUT_CAP];
    memcpy(result,g_chat_input,a);
    result[a]=0;
    int left=100-chat_units(result)-chat_units(g_chat_input+b);
    for (const unsigned char *p=(const unsigned char *)s; *p; ) {
        const unsigned char *next=pex_utf8_next_ptr(p);
        unsigned cp=pex_utf8_peek_cp(p);
        if (pex_utf8_cp_printable_for_chat(cp) && cp!=0xa7 && cp!=0xfffd &&
            cp<=0x10ffff && !(cp>=0xd800 && cp<=0xdfff)) {
            left -= cp>65535 ? 2 : 1;
            if (left<0 || a+(next-p)+strlen(g_chat_input+b)>=sizeof(result)) break;
            memcpy(result+a,p,next-p);
            a+=(int)(next-p);
        }
        p=next;
    }
    strcpy(result+a,g_chat_input+b);
    strcpy(g_chat_input,result);
    chat_select(a,0);
}

static void chat_submit(void) {
    char text[CHAT_INPUT_CAP];
    const char *start=g_chat_input;
    while (*start==' ') ++start;
    strcpy(text,start);
    int len=(int)strlen(text);
    while (len && text[len-1]==' ') text[--len]=0;
    if (len) {
        if (!chat_sent || strcmp(chat_history[chat_sent-1],text)) {
            if (chat_sent==chat_capacity && chat_capacity<1000000) {
                int cap=chat_capacity ? chat_capacity*2 : 16;
                void *more=realloc(chat_history,cap*sizeof(*chat_history));
                if (more) { chat_history=more; chat_capacity=cap; }
            }
            if (chat_sent<chat_capacity) strcpy(chat_history[chat_sent++],text);
        }
        if (g_mp_connected) pex_net_send_chat(text);
        else if (!handle_local_chat_command(text)) {
            char line[CHAT_INPUT_CAP+80];
            snprintf(line,sizeof(line),"<%s> %s",g_multiplayer_username[0]?g_multiplayer_username:"Player",text);
            hud_add_chat(line);
        }
    }
    g_chat_input[0]=0;
    if (g_screen==SCREEN_CHAT && g_sleep_ticks && !pex_virtual_keyboard_enabled()) {
        memset(&chat_edit,0,sizeof(chat_edit));
        chat_edit.history_pos=chat_sent;
    } else if (g_screen==SCREEN_CHAT) set_screen(SCREEN_INGAME);
}

static void chat_recall(int dir) {
    int pos=chat_edit.history_pos+dir;
    if (pos<0 || pos>chat_sent) return;
    if (chat_edit.history_pos==chat_sent) strcpy(chat_edit.draft,g_chat_input);
    chat_edit.history_pos=pos;
    strcpy(g_chat_input,pos==chat_sent ? chat_edit.draft : chat_history[pos]);
    chat_select((int)strlen(g_chat_input),0);
}

static void chat_scroll(int lines) {
    if (chat_edit.link[0]) return;
    chat_edit.scroll+=lines;
    if (chat_edit.scroll>g_chat_count-20) chat_edit.scroll=g_chat_count-20;
    if (chat_edit.scroll<=0) chat_edit.scroll=chat_edit.unread=0;
}

static void chat_wheel(int delta) {
    if (delta) chat_scroll((delta>0 ? 1 : -1)*(key_down_vk(VK_SHIFT)?1:7));
}

static int chat_name_matches(const char *name) {
    if (!name || !*name) return 0;
    for (const char *p=chat_edit.prefix; *p; ++p,++name)
        if (!*name || tolower((unsigned char)*p)!=tolower((unsigned char)*name)) return 0;
    return 1;
}

static void chat_complete(void) {
    if (!chat_edit.cycle) {
        int start=chat_word(chat_edit.caret,-1);
        int n=chat_edit.caret-start;
        if (!n) return;
        chat_edit.start=start;
        memcpy(chat_edit.prefix,g_chat_input+start,n);
        chat_edit.prefix[n]=0;
    }
    const char *names[PEX_NET_MAX_PLAYERS
#ifdef J47_PROFILE_MAX
        + J47_PROFILE_MAX
#endif
        + 1];
    int count=0;
    if (!g_mp_connected) {
        const char *self=g_multiplayer_username[0]?g_multiplayer_username:"Player";
        if (chat_name_matches(self)) names[count++]=self;
    }
#ifdef J47_PROFILE_MAX
    else if (g_mp_join_backend==PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE) {
        for (int i=0;i<J47_PROFILE_MAX;++i) {
            J47Profile *p=&g_j47.profiles[i];
            if (p->used && p->listed && chat_name_matches(p->name)) names[count++]=p->name;
        }
    }
#endif
    else for (int i=0;i<g_mp_player_count && i<PEX_NET_MAX_PLAYERS;++i)
        if (chat_name_matches(g_mp_players[i].name)) names[count++]=g_mp_players[i].name;
    if (!count) return;
    if (count>1) {
        char list[512]="";
        for (int i=0;i<count;++i) {
            if (strlen(list)+strlen(names[i])+3>sizeof(list)) { hud_add_chat(list); list[0]=0; }
            if (*list) strcat(list,", ");
            strcat(list,names[i]);
        }
        hud_add_chat(list);
    }
    int choice=chat_edit.cycle%count;
    chat_edit.anchor=chat_edit.start;
    chat_replace(names[choice]);
    chat_edit.cycle=choice+1;
}

static int chat_copy(const char *s) {
#if defined(PEX_PLATFORM_SDL2)
    return SDL_SetClipboardText(s)==0;
#elif defined(_WIN32) && !defined(PEX_PLATFORM_XBOX_UWP)
    if (!OpenClipboard(g_hwnd)) return 0;
    HGLOBAL data=GlobalAlloc(GMEM_MOVEABLE, (strlen(s)+1)*sizeof(WCHAR));
    WCHAR *out=data ? GlobalLock(data) : NULL;
    int ok=0;
    if (out) {
        int n=MultiByteToWideChar(CP_UTF8,0,s,-1,out,(int)strlen(s)+1);
        GlobalUnlock(data);
        ok=n && EmptyClipboard() && SetClipboardData(CF_UNICODETEXT,data);
    }
    if (!ok && data) GlobalFree(data);
    CloseClipboard();
    return ok;
#else
    (void)s;
    return 0;
#endif
}

static void chat_paste(void) {
#if defined(PEX_PLATFORM_SDL2)
    char *s=SDL_GetClipboardText();
    if (s && *s) chat_replace(s);
    SDL_free(s);
#elif defined(_WIN32) && !defined(PEX_PLATFORM_XBOX_UWP)
    if (!OpenClipboard(g_hwnd)) return;
    HANDLE h=GetClipboardData(CF_UNICODETEXT);
    const WCHAR *w=h ? GlobalLock(h) : NULL;
    if (w) {
        int n=WideCharToMultiByte(CP_UTF8,0,w,-1,NULL,0,NULL,NULL);
        char *s=n ? malloc(n) : NULL;
        if (s && WideCharToMultiByte(CP_UTF8,0,w,-1,s,n,NULL,NULL)) chat_replace(s);
        free(s);
        GlobalUnlock(h);
    }
    CloseClipboard();
#endif
}

static void chat_key(int vk, int ctrl, int shift) {
    if (chat_edit.link[0]) {
        if (vk==VK_ESCAPE) chat_edit.link[0]=0;
        return;
    }
    if (vk==VK_TAB) { chat_complete(); return; }
    chat_edit.cycle=0;
    if (vk==VK_ESCAPE) {
        if (g_sleep_ticks) bed_wake(0);
        else { g_chat_input[0]=0; set_screen(SCREEN_INGAME); }
    }
    else if (vk==VK_RETURN) chat_submit();
    else if (vk==VK_UP || vk==VK_DOWN) chat_recall(vk==VK_UP?-1:1);
    else if (vk==VK_PRIOR || vk==VK_NEXT) chat_scroll(vk==VK_PRIOR?19:-19);
    else if (vk==VK_HOME || vk==VK_END) chat_select(vk==VK_HOME?0:(int)strlen(g_chat_input),shift);
    else if (ctrl && vk=='A') { chat_edit.anchor=0; chat_edit.caret=(int)strlen(g_chat_input); }
    else if (ctrl && vk=='V') chat_paste();
    else if (ctrl && (vk=='C' || vk=='X')) {
        int a=chat_edit.anchor, b=chat_edit.caret;
        if (a>b) { int t=a; a=b; b=t; }
        char selected[CHAT_INPUT_CAP];
        memcpy(selected,g_chat_input+a,b-a);
        selected[b-a]=0;
        if (a!=b && chat_copy(selected) && vk=='X') chat_replace("");
    } else if (vk==VK_LEFT || vk==VK_RIGHT || vk==VK_BACK || vk==VK_DELETE) {
        int dir=(vk==VK_LEFT || vk==VK_BACK)?-1:1;
        int pos=ctrl?chat_word(chat_edit.caret,dir):chat_step(chat_edit.caret,dir);
        if (vk==VK_BACK || vk==VK_DELETE) {
            if (chat_edit.anchor==chat_edit.caret) chat_edit.anchor=pos;
            chat_replace("");
        } else chat_select(pos,shift);
    }
}

static int chat_width(int start, int end) {
    char part[CHAT_INPUT_CAP];
    if (end<=start) return 0;
    memcpy(part,g_chat_input+start,end-start);
    part[end-start]=0;
    return text_width_chat_plain(part);
}

static int chat_view_end(void) {
    int width=g_gui_w-14;
    if (width<1) width=1;
    int start=chat_edit.view;
    if (start>chat_edit.caret) start=chat_edit.caret;
    while (start<chat_edit.caret && chat_width(start,chat_edit.caret)>width)
        start=chat_step(start,1);
    while (start && chat_width(chat_step(start,-1),chat_edit.caret)<=width)
        start=chat_step(start,-1);
    chat_edit.view=start;
    int end=chat_edit.caret;
    while (g_chat_input[end] && chat_width(start,chat_step(end,1))<=width) end=chat_step(end,1);
    return end;
}

static Button chat_link_button(int i) {
    const char *labels[]={tr_key_default("gui.yes","Yes"),tr_key_default("chat.copy","Copy link"),
                          tr_key_default("gui.no","No")};
    int w=(g_gui_w-10)/3;
    if (w>100) w=100;
    Button b={.x=(g_gui_w-w)/2+(i-1)*(w+4),.y=g_gui_h/2+22,.w=w,.h=20,.visible=1,.enabled=1};
    snprintf(b.label,sizeof(b.label),"%s",labels[i]);
    return b;
}

/* Only HTTP(S) hosts and plain domain names are links. Never pass arbitrary
   schemes, credentials, or control characters to the platform launcher. */
static int chat_link(const char *word) {
    const char *host=word;
    if (!strncmp(host,"https://",8)) host+=8;
    else if (!strncmp(host,"http://",7)) host+=7;
    const char *end=host, *dot=NULL;
    for (; *end && *end!='/'; ++end) {
        if (*end=='.') dot=end;
        else if (!isalnum((unsigned char)*end) && *end!='-' && *end!='_') return 0;
    }
    if (!dot || dot-host<2 || end-dot<3 || end-dot>4) return 0;
    for (const char *p=dot+1;p<end;++p) if (*p<'a' || *p>'z') return 0;
    for (;*end;++end) {
        if ((unsigned char)*end<=32 || *end==127 || strchr("\\\"<>^|`{}",*end)) return 0;
        if (*end=='%' && (!isxdigit((unsigned char)end[1]) || !isxdigit((unsigned char)end[2]))) return 0;
    }
    if (strlen(word)+8>sizeof(chat_edit.link)) return 0;
    chat_edit.link_prefix=word==host ? 7 : 0;
    snprintf(chat_edit.link,sizeof(chat_edit.link),"%s%s",word==host?"http://":"",word);
    return 1;
}

static void chat_click(int x, int y) {
    if (*chat_edit.link) {
        for (int i=0;i<3;i++) {
            Button b=chat_link_button(i);
            if (!button_hover(&b,x,y)) continue;
            if (i==0 && !pex_open_external_url(chat_edit.link)) hud_add_chat("Unable to open link.");
            if (i==1 && !chat_copy(chat_edit.link+chat_edit.link_prefix)) hud_add_chat("Clipboard unavailable.");
            chat_edit.link[0]=0;
            break;
        }
        return;
    }
    if (y>=g_gui_h-14) {
        int end=chat_view_end(), i=chat_edit.view;
        while (i<end && chat_width(chat_edit.view,chat_step(i,1))<=x-4) i=chat_step(i,1);
        chat_select(i,0);
        return;
    }
    int dy=g_gui_h-48-pex_xinput_hud_bottom_offset()+7-y;
    int row=dy/9+chat_edit.scroll;
    if (dy<0 || dy>=180 || row>=g_chat_count || x<3 || x>=323) return;
    /* A wrapped URL must resolve to the entire word, even if the click
       lands on its second line. Never offer a truncated destination. */
    while (row+1<g_chat_count && g_chat_lines[row+1].continues) {
        ++row;
        x+=hud_chat_visible_width(g_chat_lines[row].text);
    }
    char plain[1024];
    size_t n=0;
    for (;;) {
        for (const unsigned char *p=(const unsigned char *)g_chat_lines[row].text;*p;) {
            int fmt=hud_chat_format_token_len(p);
            if (fmt) { p+=fmt; continue; }
            const unsigned char *next=pex_utf8_next_ptr(p);
            if (n+(next-p)>=sizeof(plain)) return;
            memcpy(plain+n,p,next-p);
            n+=next-p;
            p=next;
        }
        if (!g_chat_lines[row].continues) break;
        if (!row) return;
        --row;
    }
    plain[n]=0;
    for (char *p=plain; *p;) {
        char *end=strchr(p,' ');
        if (end) *end=0;
        int w=text_width_chat_plain(p);
        if (x<3+w) { chat_link(p); break; }
        if (!end) break;
        x-=w+text_width_chat_plain(" ");
        if (x<3) break;
        p=end+1;
    }
}
