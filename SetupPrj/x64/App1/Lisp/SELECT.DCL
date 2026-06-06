sel_sub2 : dialog {
   label = "SELECT"; // VALUE
   :button
   {
      label    = "0";
      key      = "bt1"; 
	  width = 13;
	  fixed_width = true;
   }
   :button
   {
      label    = "90";
      key      = "bt2"; 
	  width = 13;
	  fixed_width = true;
   }
	:ok_cancel : column  //row
	{
		: column  //row 
		{
			alignment = centerd;
			:ok_button	{	label = "180";	is_default = flase; 	key   = "bt3"; width = 13; fixed_width = true;	}	 //
			:cancel_button	{	label = "270"; width = 13; key   = "bt4";	fixed_width = true;}
		}
	}
}
sel_sub1 : dialog {
   label = "SELECT"; // VALUE
   :button
   {
      label    = "600";
      key      = "bt1"; 
	  width = 13;
	  fixed_width = true;
   }
   :button
   {
      label    = "700";
      key      = "bt2"; 
	  width = 13;
	  fixed_width = true;
   }
   :button
   {
      label    = "800";
      key      = "bt3"; 
	  width = 13;
	  fixed_width = true;
   }
	:ok_cancel : column  //row
	{
		: column  //row 
		{
			alignment = centerd;
			:ok_button	{	label = "1000";	is_default = flase; 	key   = "bt4"; width = 13; fixed_width = true;	}	 //
			:cancel_button	{	label = "2000"; width = 13; key   = "bt5";	fixed_width = true;}
		}
	}
}
