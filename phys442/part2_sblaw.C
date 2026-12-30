{
  
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Stefan-Boltzmann Linear Plot", 1000, 700);
   c1->SetGrid();


   TGraphErrors *mygraph = new TGraphErrors("part2_sb_data.txt");
   mygraph->SetTitle("Stefan-Boltzmann Law (Linear Scale)");
   mygraph->SetMarkerStyle(21);
   mygraph->SetMarkerColor(kBlue);

   mygraph->Draw("AP"); 
   
  
   mygraph->GetXaxis()->SetTitle("Temperature T (K)");
   mygraph->GetYaxis()->SetTitle("Net Sensor Voltage V_{net} (V)");


   mygraph->GetXaxis()->SetLimits(1000, 1700);
   mygraph->SetMinimum(0);
   mygraph->SetMaximum(3.0);

                                                                                             
   TF1 *fitline = new TF1("fitline", "[0]*TMath::Power(x, [1])", 1000, 1600);
   
  
   fitline->SetParameters(1e-12, 4.0); 
   fitline->SetLineColor(kRed);
   fitline->SetLineWidth(3);
   
   mygraph->Fit(fitline, "R");
}                                                     
