close all
clear
clc;

% 1) Citim semnalul:
[x, Fs] = audioread("guitar1.wav"); 

% stereo -> mono 
if size(x, 2) > 1
    x = x(:, 1);
end

% reproducem semnalul original:
sound(x, Fs);

pause(length(x)/Fs + 0.5); % pauza pentru a asculta tot;

% 2) Semnalul in domeniul timp:
T = length(x)/Fs; 
t = 0:1/Fs:T-1/Fs;

figure(1);
subplot(2,1,1); % impartim figura 1 in doua: sus original, jos procesat
plot(t,x);
ylabel('Amplitudine');
xlabel('Timp(s)');
title('Semnal ORIGINAL (Timp)');
grid on;


xlim([0.5 0.51]); % zoom pe o mica bucata pentru observarea formei de unda


% 3) Semnalul in domeniul frecventa:
X = fft(x);
f = 0:Fs/length(X):Fs/2-Fs/length(X);

figure(2);
% afisare logaritmica
semilogx(f, 20*log10(abs(X(1:end/2,:))), 'b'); 
hold on; 


% 4) Procesarea semnalului:


Drive = 20;   

% Din punct de vedere auditiv:
% drive 1-5 => overdrive clasic
% drive 20-100 => distortion agresiv



OutputLevel = 0.5; % Volumul de iesire

% Din punct de vedere matematic:

% soft clipping:
 % y_dist = (2/pi) * atan(x * Drive) * OutputLevel;

% hard clipping:
  y_dist = x * Drive;

  y_dist(y_dist > 1) = 1;   % taie tot ce depășește 1
  y_dist(y_dist < -1) = -1; % taie tot ce e sub -1
 
  y_dist = y_dist * OutputLevel;

% 5) Observarea noului semnal, dupa procesare:

% redare sunet distorsionat
sound(y_dist, Fs);

% afisare in timp:
figure(1);
subplot(2,1,2); 
plot(t, y_dist, 'r'); % Cu rosu sa se vada diferenta
ylabel('Amplitudine');
xlabel('Timp(s)');
title(['Semnal DISTORSIONAT (Drive = ' num2str(Drive) ')']);
grid on;
xlim([0.5 0.51]); % zoom pentru a observa varfurile "taiate". 

% afisare in frecventa:
Y = fft(y_dist);

figure(2);
% suprapunem spectrul semnalului distorsionat (rosu) peste cel original (albastru) 
semilogx(f, 20*log10(abs(Y(1:end/2,:))), 'r');

xlabel('Frecventa(Hz)');
ylabel('Amplitudine(dB)');
title('Spectru Comparativ: Original (Albastru) vs Distorsionat (Rosu)');
legend('Original', 'Distorsionat');
grid on;
