// MODE_BATTERY ("BATT", the menu's ABOUT) and MODE_SYSINFO ("DIAG", the menu's SD): the battery and the system's state
// (RAM, stacks, load, boot failures: proposition 06). Modes of src/modes/ (proposition 05), included at the end of main.cpp.

static void battDraw(char* buf, size_t bufN) {
    oled.drawStr(0,0,"BATTERIE"); oled.drawHLine(0,9,128);
    float battV = s_battVSmooth;
    float pct = constrain((battV - 6.0f) / 2.4f * 100.0f, 0.0f, 100.0f);
    oled.setFont(u8g2_font_9x18_tf);
    snprintf(buf, bufN, "%.2f V", battV);
    { int tw=oled.getStrWidth(buf); oled.drawStr((128-tw)/2, 32, buf); }
    oled.setFont(u8g2_font_5x7_tf);
    snprintf(buf, bufN, "%.0f %%", pct);
    { int tw=oled.getStrWidth(buf); oled.drawStr((128-tw)/2, 48, buf); }
    const int BX=8,BY=58,BW=104,BH=20;
    oled.drawFrame(BX,BY,BW,BH);
    oled.drawBox(BX+BW,BY+BH/2-3,4,6);
    int fillW=(int)(pct/100.0f*(BW-4));
    if(fillW>0) oled.drawBox(BX+2,BY+2,fillW,BH-4);
    {
        char pb[6]; snprintf(pb,sizeof(pb),"%.0f%%",pct);
        int px=BX+(BW-oled.getStrWidth(pb))/2;
        if(fillW>BW/2){oled.setDrawColor(0);oled.drawStr(px,BY+BH-5,pb);oled.setDrawColor(1);}
        else oled.drawStr(px,BY+BH-5,pb);
    }
    const char* status = battV>8.0f?"PLEINE":pct>60.0f?"OK":pct>25.0f?"Moyen":pct>8.0f?"Faible":"CRITIQUE !";
    { int tw=oled.getStrWidth(status); oled.drawStr((128-tw)/2,98,status); }
#ifdef GRVEP_HWV2
    snprintf(buf,bufN,"raw:%d %umV",(int)hwv2BattRaw(),(unsigned)hwv2BattMv());
#else
    snprintf(buf,bufN,"raw:%d",(int)muxCache[1]);
#endif
    oled.drawStr(0,110,buf);
    oled.drawStr(20,122,"Click = menu");
}

static void diagDraw(char* buf, size_t bufN) {
    float battV2 = s_battVSmooth;
    float pct2   = constrain((battV2 - 6.0f) / 2.4f * 100.0f, 0.0f, 100.0f);
    oled.setFont(u8g2_font_4x6_tf);
    oled.drawStr(0,0, "[ GrvEP v2 // DIAG   ]");
    oled.drawStr(0,8, "======================");
    snprintf(buf,bufN,"BATT: %.2fV %3.0f%% [%s]",
             battV2,pct2,battV2>8.0f?"FULL":pct2>60.0f?"OK":pct2>25.0f?"LOW":"!!!!");
    oled.drawStr(0,16,buf);
    // The RAM, live (proposition 06): free now / lowest since boot / largest block, in KB; each task's
    // stack high water (bytes never used: the margin left), the render load and the first boot failure.
    snprintf(buf,bufN,"PSRAM:%u/%ukB min:%u",
             (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM)/1024),(unsigned)(ESP.getPsramSize()/1024),
             (unsigned)(heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM)/1024));
    oled.drawStr(0,24,buf);
    snprintf(buf,bufN,"INT:%ukB min:%u blk:%u",
             (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)/1024),
             (unsigned)(heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL)/1024),
             (unsigned)(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)/1024));
    oled.drawStr(0,32,buf);
    snprintf(buf,bufN,"CPU:%uMHz BPM:%d LOAD:%2.0f%%",(unsigned)ESP.getCpuFreqMHz(),bpm,audioLoad()*100.0f);
    oled.drawStr(0,40,buf);
    if (sdReady) {
        uint32_t sdTotalMB = (uint32_t)(SD.totalBytes() / (1024*1024));
        uint32_t sdUsedMB  = (uint32_t)(SD.usedBytes()  / (1024*1024));
        snprintf(buf,bufN,"SD:%luMB  used:%luMB",sdTotalMB,sdUsedMB);
    } else {
        snprintf(buf,bufN,"SD: not mounted");
    }
    oled.drawStr(0,48,buf);
    snprintf(buf,bufN,"FX:%d/%d  Vol:%.0f%%  %s",
             fxOrderCount,(int)FX_COUNT,volume*100,shapeNames[currentShape]);
    oled.drawStr(0,56,buf);
    oled.drawStr(0,64,"== STACK (free bytes) ==");
    snprintf(buf,bufN,"loop:%u hdlr:%u",(unsigned)uxTaskGetStackHighWaterMark(nullptr),
             (unsigned)(s_audioHandlerHandle?uxTaskGetStackHighWaterMark(s_audioHandlerHandle):0));
    oled.drawStr(0,72,buf);
    snprintf(buf,bufN,"led:%u disp:%u",
             (unsigned)(s_ledTaskHandle?uxTaskGetStackHighWaterMark(s_ledTaskHandle):0),
             (unsigned)(s_displayTaskHandle?uxTaskGetStackHighWaterMark(s_displayTaskHandle):0));
    oled.drawStr(0,80,buf);
    snprintf(buf,bufN,"ERR:%s",bootError()[0]?bootError():"none");
    oled.drawStr(0,88,buf);
    snprintf(buf,bufN,"CRASH:%s DROP:%u",crashLastLine()[0]?crashLastLine():"none",(unsigned)audioCmdDrops());   // (proposition 13)
    oled.drawStr(0,96,buf);
    // the tracks' cache (2026-12-27, src/freeze_ui.inc): each unit's phase (- live, r recording, o ready, C heard from the cache, w), its memory, the load now
    { char c[FRZ_UNITS + 1]; for (int u = 0; u < FRZ_UNITS; u++) c[u] = "-roCw."[simtFrz(u == FRZ_U_ONDE ? 10 : u) % 6]; c[FRZ_UNITS] = 0;
      snprintf(buf,bufN,"CACHE:%s %uK NOW:%d%%",c,(unsigned)simtFrz(7),audioLoadFast()/10); }
    oled.drawStr(0,104,buf);
    static bool blink2=false; static uint32_t lastBlink2=0;
    if(millis()-lastBlink2>500){blink2=!blink2;lastBlink2=millis();}
    snprintf(buf,bufN,"> UP:%lus%s",(unsigned long)(millis()/1000),blink2?" _":"");
    oled.drawStr(0,112,buf);
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(20,127,"Click = menu");
}
