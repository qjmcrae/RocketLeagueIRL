// // ************************   DISP_LCD_INFO   ************************//

// General funcionality of LCD
void disp_lcd_info() {

  disp_time = disp_time + disp_delay;

  if (LCD_screen_old != LCD_screen)  // if screen changes, clear old screen
  {
    lcd.clear();
    LCD_screen_old = LCD_screen;
  }

  switch (LCD_screen) {
    case 0:  // Title screen
      Title_Screen();
      break;
    case 1:  // Main Screen
      Main_Screen();
      break;
    case 2:  // Position Information
      Collision_Screen();
      break;
    // case 4:  // Radio Information
    //   Radio_Screen();
    //   break;
    case 3:  // Battery Information
      Battery_Screen();
      break;
    default:
      lcd.setCursor(0, 1);
      lcd.print(F("**Undefined Screen**"));
      lcd.setCursor(5, 2);
      lcd.print(LCD_screen);
      break;
  }
}



// ****************************************************//

// Specific Screen layouts

void Title_Screen() {  // Title screen
  //   01234567890123456789
  //0     
  //1     
  //2     
  //3     
  lcd.setCursor(0, 0);
  lcd.print(F("  RocketLeagueIRL   "));
  lcd.setCursor(0, 1);
  lcd.print("Team: ");
  lcd.print(team);
}

void Main_Screen() {  //
  // Main Screen
  //   01234567890123456789
  //0
  //1  
  //2  
  //3  
  lcd.setCursor(0, 0);
  lcd.print(F("Dist:         "));
  lcd.setCursor(5,0);
  lcd.print(dist_lidar_ft,1);
  lcd.setCursor(0,1);
  lcd.print(F("Throttle:           "));
  lcd.setCursor(9,1);
  lcd.print(esc_command);
  lcd.setCursor(0,2);
  lcd.print("speed:          ");
  lcd.setCursor(9,2);
  lcd.print(closing_speed);
  lcd.setCursor(0,3);
  lcd.print("alpha:    ");
  lcd.setCursor(7,3);
  lcd.print(alpha_speed);
  lcd.setCursor(10, 1);

}

void Collision_Screen() {  // Radio Information
  //   01234567890123456789
  //0  
  //1  
  //2  
  //3  

  lcd.setCursor(0, 0);
  lcd.print(F("Collision/Reduction "));
  lcd.setCursor(0,1);
  lcd.print(F("Min:      Max:      "));
  lcd.setCursor(4,1);
  lcd.print(min_pulse_throttle);
  lcd.setCursor(14,1);
  lcd.print(max_pulse_throttle);
  lcd.setCursor(0,2);
  lcd.print(F("TTI:       /        "));
  lcd.setCursor(4,2);
  lcd.print(constrain(time_to_impact,-9.9,9.9),1);
  lcd.setCursor(13,2);
  lcd.print(TTI_threshold,1);
  lcd.setCursor(0,3);
  lcd.print(F("CS:        /        "));
  lcd.setCursor(4,3);
  lcd.print(closing_speed,1);
  lcd.setCursor(13,3);
  lcd.print(closing_speed_threshold,1);
}

void Battery_Screen() {  // Battery Information
  //   01234567890123456789
  //0     Battery Status
  //1  Cell 1: ##.## V
  //2  Cell 2: ##.## V
  //3  Total : ##.## V
  // calc_batt_voltage();  // measure battery voltage
  lcd.setCursor(0, 0);
  lcd.print(F("   Battery Status   "));
  if (LOW_BATTERY) {
    lcd.setCursor(0, 1);
    lcd.print("WARNING:Low Battery!");
  }
  lcd.setCursor(0, 2);
  lcd.print(F("Min Batt: "));
  lcd.print(volts_min);
  lcd.print(F(" V"));

  lcd.setCursor(0, 3);
  lcd.print(F("Battery : "));
  lcd.print(volts_total);
  lcd.print(F(" V"));
}

