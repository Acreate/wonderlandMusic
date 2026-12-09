#ifndef APPLICATION_H_H_HEAD__FILE__
#define APPLICATION_H_H_HEAD__FILE__
#include <QApplication>

class Application : public QApplication {
public:
	Application( int &argc, char **argv, int i );
	Application( int &argc, char **argv );
	~Application( ) override;
};

#endif // APPLICATION_H_H_HEAD__FILE__
