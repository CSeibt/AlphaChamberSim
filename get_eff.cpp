//This macro does something
//H.Wilsenach Some Day

void get_eff(){

  TFile *f = new TFile("./build/test_platinum.root","READ");
  TTree *in; f->GetObject("Detector",in);

  long int n_1 = in->Draw("Energy","Energy>1.5");
  long int n_2 = in->Draw("Weight","Weight>1.5","same");

  long int T = 1000000;
  cout << n_1 << " " << n_2 << endl;
  cout << n_1-n_2 << endl;

  double av = 0.5*double(n_1+n_2)/double(T);
  double sys = 0.5*double(n_1-n_2)/double(T);
  double stat_err = 1./sqrt(1.E6);
  cout <<" Eff = " << av << " +/- " << sys << " +/- " <<  av*stat_err <<endl;
  cout <<" Eff = " << av/av << " +/- " << sys/av << " +/- " <<  (av*stat_err)/av <<endl;
  cout << "Final Eff = " << av << "  " << sqrt(sys*sys + (av*stat_err)*(av*stat_err) ) << endl;

  return;
  
}
