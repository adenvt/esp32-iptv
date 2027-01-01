#include "video.h"

Video::Video()
    : drawTask(new TaskHandle_t()), jpeg(new JPEGDEC()), display(new LGFX_TEmbed()), queue(new Queue(3))
{
}

Video::~Video()
{
  delete this->queue;
  delete this->drawTask;
  delete this->display;
}

int Video::drawImage(JPEGDRAW *img)
{
  Video *self = (Video *)img->pUser;

  self->display->pushImage(img->x, img->y, img->iWidth, img->iHeight, reinterpret_cast<const lgfx::swap565_t*>(img->pPixels));

  return 1;
}

void Video::feed(const uint8_t *data, const size_t size, const unsigned long start, const unsigned long end)
{
  this->queue->add(data, size, start, end);
}

void Video::draw(void *v)
{
  Video *self = (Video *)v;

  unsigned long start = millis();

  self->jpeg->openRAM(self->data, self->size, Video::drawImage);
  self->jpeg->setUserPointer(self);
  self->jpeg->setPixelType(RGB565_BIG_ENDIAN);
  self->jpeg->decode(0, 0, 0);
  self->jpeg->close();

  log_d("[VIDEO] Render image: %dms", millis() - start);

  delete[] self->data;

  self->isDrawing = false;
  self->size = 0;

  vTaskDelete(*self->drawTask);
}

void Video::pushImage(uint8_t *data, size_t size)
{
  if (!this->isDrawing)
  {
    this->data = new uint8_t[size];
    this->size = size;
    this->isDrawing = true;

    memcpy(this->data, data, size);
    xTaskCreatePinnedToCore(Video::draw, "draw", 10000, this, 0, this->drawTask, 0);
  }
}

void Video::begin()
{
  pinMode(PIN_POWER_ON, OUTPUT);
  digitalWrite(PIN_POWER_ON, HIGH);

  this->queue->clear();

  this->display->init();
  this->display->setRotation(3);
  this->display->setBrightness(255);
  this->display->fillScreen(TFT_BLACK);
}

void Video::loop()
{
  QueueItem *current = this->queue->current();

  if (current)
  {
    if (millis() < current->start)
      return;

    if (millis() < current->end)
      this->pushImage(current->data, current->size);

    this->queue->next();
  }
}
